# 纯 SIMT 块内与跨块的一次性倒计数

`<asc/latch>` 在 C++17 和 C++20 提供 `asc::latch<Scope>`。Host 可包含头文件并查询静态上限 `max()`。计数构造和同步操作用于 Ascend 950PR/950DT 的纯 SIMT 核函数，在 Host、混合 SIMT VF 和 AIV 控制段调用时编译报错。

## 选择同步作用域

- `asc::memory_scope::block` 用于同一线程块内的参与者。各 Warp 可以把段和写入普通全局内存（GM）或本块共享缓冲区（UB），再扣减计数。负责汇总的线程等到归零后读取段和。
- `asc::memory_scope::device` 用于同一设备上同一次核函数调用的参与者。不同线程块可以把段和分别写入 GM，再扣减同一个计数。等待块即使先前读过这些位置，成功等待后也能读到各块发布的新值。

两种作用域都由调用方提供对齐、可写的 GM 存储，构造一个对象并将初始化结果同步给全部参与者。块内可由一个线程构造后让整个块执行 `asc_syncthreads()`。跨块可在同一条流的前一个核函数中完成构造。析构或复用存储前须结束全部访问。对象禁止默认构造、复制和移动。

## 公开操作

| 接口 | 用法 |
| --- | --- |
| `explicit latch(asc::std::ptrdiff_t expected) noexcept` | 以待完成的工作份数初始化，初值可从 0 到 `max()`。 |
| `static constexpr asc::std::ptrdiff_t max() noexcept` | 返回最大初值 `2147483647`。 |
| `void count_down(asc::std::ptrdiff_t update = 1) noexcept` | 原子扣减已完成的份数后返回。 |
| `bool try_wait() const noexcept` | 观察到零返回 `true`，观察到正数返回 `false`。 |
| `void wait() const noexcept` | 等待计数归零。 |
| `void arrive_and_wait(asc::std::ptrdiff_t update = 1) noexcept` | 扣减后等待归零。 |

初值为 0 时对象已完成，初始数据由构造后的同步发布。扣减量可以为 0，须非负且不超过扣减时的剩余计数。归零后对象持续完成，任意数量的等待者均可重复等待。

## 完成条件与可见性

`wait()`、`arrive_and_wait()` 返回或 `try_wait()` 返回 `true` 后，可以读取每个贡献者在登记工作前写入的作用域内共享数据。两种作用域都用原子比较交换更新剩余计数。两种作用域在扣减前、观察到零后均使用设备级栅栏。块内模式的同步保证仅覆盖当前线程块。跨块模式的读端在观察到零后还会使本核数据缓存失效。

等待期间须保证后续扣减能够执行。同一 Warp 中的等待分支可能挡住负责扣减的分支。跨块等待时，如果等待块占满执行资源，尚未调度的贡献块就无法启动。循环调用 `try_wait()` 也要满足这一条件。

在包含头文件前定义 `asc_stl_lib_enable_device_assertions` 可启用先决条件检查，检查失败时终止执行。默认关闭检查，调用者始终须满足上述条件。

[块内交接与计数边界](../../test/latch/contract.asc) · [多个块发布和读取 GM 数据](../../test/latch/device.asc) · [设计 Issue #104](https://gitcode.com/cann/asc-stl/issues/104)
