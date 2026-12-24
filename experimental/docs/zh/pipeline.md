# SIMT 多阶段流水线与 GM 到 UB 复制

在 C++17 或 C++20 工程中，将 `experimental/include` 放在 `include` 前，包含 `<asc/pipeline>`。创建流水线、复制和阶段操作用于 Ascend 950PR、950DT 的纯 SIMT 核函数。Host、混合 SIMT VF 和 AIV 控制段调用这些操作会编译报错。

## 如何选择作用域

`pipeline<Scope>` 在编译期选择实现。选择时先看一个线程要读的数据由谁写入。

| 使用场景 | 创建方式 | 读取与复用 |
| --- | --- | --- |
| 每个线程只读自己搬入的数据 | `asc::make_pipeline()`，作用域为 `thread_scope_thread` | 只保证本线程的操作顺序。读完自己的数据即可复用对应的存储 |
| 一个线程需要读取同一块内其他线程搬入的数据 | `asc::make_pipeline(group, state)`，作用域为 `thread_scope_block` | 等本批所有线程提交后再读，等本槽上一轮所有线程释放后再覆盖 |

下面用一个线程块的 64 个线程处理整数 1 到 192，每批处理 64 个。两个 Warp 中位置相同的线程配成一对，线程 `t` 和 `t ^ 32` 都输出两数之和。第一批中，线程 0 和线程 32 都应得到 `1 + 33 = 34`。三个核函数使用相同的输入和独立的输出，另需包含 `<asc/std/new>`、`<simt_api/cooperative_groups.h>` 和 `<simt_api/device_sync_functions.h>`。

### 单线程各自搬齐两个数

线程 0 自己搬入 `x[0]` 和 `x[32]`，然后读 `a[0]` 和 `b[0]`，无须等线程 32。线程 32 也把这两个数各搬一次，每批共搬入 128 个整数。

```cpp
__global__ void pair_sum_thread(const int* x, int* y)
{
    __ubuf__ int a[64], b[64];
    unsigned t = threadIdx.x;
    unsigned peer = t ^ 32;
    auto p = asc::make_pipeline();

    for (unsigned base = 0; base < 192; base += 64) {
        p.producer_acquire();
        asc::memcpy_async(a + t, x + base + t, sizeof(int), p);
        asc::memcpy_async(b + t, x + base + peer, sizeof(int), p);
        p.producer_commit();

        p.consumer_wait();
        y[base + t] = a[t] + b[t];
        p.consumer_release();
    }
}
```

单线程特化不维护共享计数。当前复制在返回时已完成，`producer_acquire()` 和 `consumer_release()` 直接返回。`producer_commit()` 和 `consumer_wait()` 只执行编译器内存屏障，限制内存访问重排。仅靠这两个操作，线程 0 无法判断线程 32 是否已写完或读完。

### 两个 Warp 共享数据，轮换两个 UB 槽

这次每个线程只搬一个数，再读自己和配对线程写入的位置，每批共搬入 64 个整数。每批少搬 64 个数，是因为两个线程共享了输入。下面两种写法都把三批数据依次放进 A、B、A。循环先写入第 `i` 批，再计算第 `i - 1` 批。第一次循环只写入，最后一次只计算。

**原生 Ascend C 写法**

```cpp
__global__ void pair_sum_native(const int* x, int* y)
{
    __ubuf__ int buf[2][64];
    unsigned t = threadIdx.x;
    unsigned peer = t ^ 32;
    for (unsigned i = 0; i <= 3; ++i) {
        if (i < 3) {
            buf[i % 2][t] = x[64 * i + t];
        }
        if (i > 0) {
            unsigned k = i - 1;
            asc_syncthreads();  // 等两个 Warp 都写完，再读对方的数据
            y[64 * k + t] = buf[k % 2][t] + buf[k % 2][peer];
            asc_syncthreads();  // 等两个 Warp 都读完，再复用该槽
        }
    }
}
```

**ASC-STL 块内共享流水线写法**

调用者在 GM 中为 `State` 准备大小和对齐满足要求的可写存储。线程 0 构造共享状态，块内同步后全体线程用同一地址创建各自的句柄。每个线程都参与生产和消费。共享状态只保存交接进度和句柄数。调用者另行提供两个 UB 数据槽，并用批次编号对槽数取余来选槽。槽数是 1 到 255 之间的编译期常量。

```cpp
using State = asc::pipeline_shared_state<asc::thread_scope_block, 2>;

__global__ void pair_sum_block(const int* x, int* y, State* state)
{
    __ubuf__ int buf[2][64];
    unsigned t = threadIdx.x;
    unsigned peer = t ^ 32;
    auto group = cooperative_groups::this_thread_block();
    if (t == 0) {
        ::new (state) State();
    }
    group.sync();
    auto p = asc::make_pipeline(group, state);

    for (unsigned i = 0; i <= 3; ++i) {
        if (i < 3) {
            p.producer_acquire();
            asc::memcpy_async(&buf[i % 2][t], x + 64 * i + t, sizeof(int), p);
            p.producer_commit();
        }
        if (i > 0) {
            unsigned k = i - 1;
            p.consumer_wait();
            y[64 * k + t] = buf[k % 2][t] + buf[k % 2][peer];
            p.consumer_release();
        }
    }
}
```

| 交接时机 | 上例的原生 Ascend C 写法 | 块内共享流水线 |
| --- | --- | --- |
| 线程 0 读取线程 32 写入的 `buf[0][32]` 前 | 第一个 `asc_syncthreads()` 等所有线程写完 | `producer_commit()` 登记本线程已写完，`consumer_wait()` 等 A 上这一批的所有提交 |
| 线程 0 用第三批覆盖 `buf[0][0]` 前 | 第二个 `asc_syncthreads()` 等所有线程读完 | `consumer_release()` 登记本线程已读完，下一次申请 A 时 `producer_acquire()` 才等 A 上一轮的所有释放 |

释放 A 后，线程 0 可以先做与 A 无关的工作。这时线程 32 仍可读 A。调用者负责选对槽的地址，流水线按提交顺序跟踪可读的批次和可复用的槽。第三批提交到 A 后，下一次等待仍对应 B 中的第二批。

## 块内如何判断可读和可复用

每个句柄分别记录生产位置和消费位置。GM 共享状态中，每个槽有两个从 0 开始的累积计数。以 A 为例，第一批的提交计数达到 64 才可读，释放计数达到 64 才能写入第三批。第三批可读的条件是 A 的提交计数达到 128。B 有自己独立的两个计数。

- 提交和释放时，各线程先执行 `asc_threadfence()`，再用 `asc_atomic_add` 增加相应计数。同一 Warp 的活动线程更新同一计数时，由一个线程按活动线程数合并登记。
- 申请时检查释放计数，等待读取时检查提交计数。普通等待用 `asc_atomic_add(counter, 0u)` 轮询。同一 Warp 的活动线程等待同一计数和目标值时，由一个线程轮询。满足条件后，各线程执行 `asc_threadfence()` 再返回。每次栅栏前后都有编译器内存屏障。

`consumer_wait()` 返回后，等待线程可以看到块内各参与线程在本阶段提交前对普通 GM 和共享 UB 的写入。交接范围限于同一线程块。所有参与者都要完成最后一批的等待和释放，之后可以显式 `quit()`，也可以在析构时退出。所有参与者退出后才可重建或复用共享状态。

一个句柄只能移动构造。移动后由新句柄继续操作，原句柄和已退出的句柄只可析构。共享状态不可复制或移动。块内各线程的进度可以不同，阶段顺序须一致。所有槽都在使用时，应先消费并释放最早的一批，再申请下一批。若全体线程都在等空槽，就没有线程能执行释放。等待另一分支提交或释放时，也须保证对方有机会执行。

## 关联复制

取得生产阶段后，在提交前可多次调用 `asc::memcpy_async`。源区间位于 GM，目的区间位于本块 UB。首期六个重载都由参与线程同步完成复制，返回 `asc::async_contract_fulfillment::none`。返回值说明完成方式，`async` 留给硬件异步路径。双缓冲本身不提供硬件异步搬运与计算的重叠。

- `memcpy_async(group, dst, src, bytes, pipe)` 有四个重载。完整的 `cooperative_groups::thread_block` 按相同顺序协作复制同一区间，每个线程使用自己的句柄。各线程分担不同的字节，返回前执行 `group.sync()`，零字节时也要会合。
- `memcpy_async(dst, src, bytes, pipe)` 有两个重载，各线程独立复制自己的区间。并发写入的区间须互不重叠。上面两种流水线都使用这一形式。块内共享数据仍要通过阶段操作交接。

两组都接受同类型的可平凡复制元素指针或 `void` 指针。长度以字节计，可用 `asc::std::size_t` 或 `asc::aligned_size_t<A>`。显式对齐时，`A` 是正的 2 的幂，类型化复制还须满足 `A >= alignof(T)`。启用断言时，构造 `aligned_size_t<A>` 会检查字节数是 `A` 的整数倍。非零长度复制开始前还会检查源地址、目标地址及实际字节数均按 `A` 对齐。UB 偏移 0 满足对齐要求。零字节复制不检查地址对齐，也不访问数据，但组调用仍须全员参加。

调用者保证两段存储有效、容量足够、互不重叠，并把地址交给正确的槽。各在用槽须占用不同的存储。源数据在复制完成前保持稳定，目的区间保留到所有读者释放。直接通过指针访问 UB 也须遵守交接顺序。

## 限时等待

块共享版的 `consumer_wait_for` 使用 SIMT 计数器。使用它时，须在相关翻译单元中一致定义 `asc_stl_lib_experimental_simt_clock_hz`，取值为该设备配置下已确认的稳定计数频率，单位 Hz。正时长向上取整到计数器刻度，最大间隔为 2⁶³ − 1 个刻度。未配置时该成员禁用。`consumer_wait_until` 直接使用给定时钟的 `Clock::now()`，要求设备可读且可与截止时间比较。

两种调用都先检查当前阶段，已就绪则返回 `true`，与普通等待有相同的可见性。零时长、负时长和已过期的截止时间只检查一次。超时返回 `false`，保留原来的消费位置。须在等待成功后才能读数据并释放。

单线程流水线的两个限时成员均执行普通等待后返回 `true`。

## 单线程的批次等待与屏障交接

`asc::pipeline_consumer_wait_prior<N>(pipe)` 等待最近 N 批之前的操作，0 表示等待全部。同步复制返回时所有已发起的批次均已完成。`asc::pipeline_producer_commit(pipe, barrier)` 将本线程此前的复制交给块屏障，复制已完成，调用者仍须按原计数在屏障上登记到达，等待成功后才能由其他线程读取。

本头沿用 `<asc/atomic>` 的 `memory_scope`。与实验原子头一起使用时，`thread_scope_thread` 对应 `memory_scope::thread`。旧版原子头只为块和设备命名，单线程流水线统一使用 `asc::thread_scope_thread`。

## 调用条件与返回值

单线程流水线的 `quit()` 总是返回 `true`。块级流水线须使用有效的共享状态。移交所有权或调用 `quit()` 后，原句柄只可析构。启用检查后，再次从原句柄移动构造、将它传入任一 `memcpy_async` 重载（包括复制 0 字节），或通过它生产、消费和退出时都会终止执行。定时等待超时仍返回 `false`，块内只有最后一个退出的所有者从 `quit()` 得到 `true`。

在包含头文件前定义 `asc_stl_lib_enable_device_assertions` 可启用先决条件检查，检查失败时终止执行。默认关闭检查，调用者始终须满足上述条件。

## 相关实现与测试

[两种作用域的阶段操作](../../include/asc/__pipeline/stages.h) · [计数与栅栏](../../include/asc/__pipeline/state.h) · [复制](../../include/asc/__pipeline/copy.h)

[设计 #105](https://gitcode.com/cann/asc-stl/issues/105) · [单线程与块屏障](../../test/pipeline/contract.asc) · [双缓冲](../../test/pipeline/ring.asc) · [跨 Warp 交接](../../test/pipeline/handoff.asc) · [定时等待](../../test/pipeline/timed.asc)
