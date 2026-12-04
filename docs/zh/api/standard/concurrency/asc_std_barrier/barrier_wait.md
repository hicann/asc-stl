# asc::std::barrier::wait

## 产品支持情况

<!-- npu="950" id1 -->
- Ascend 950PR&950DT系列产品：支持
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3系列产品：不支持
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2系列产品：不支持
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2推理产品：不支持
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas推理系列产品AI Core：不支持
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas推理系列产品Vector Core：不支持
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas训练系列产品：不支持
<!-- end id7 -->

## 功能说明

头文件路径为：`<asc/std/barrier>`。

`asc::std::barrier::wait`等待令牌所属阶段完成。若该阶段刚刚结束，wait 可以立即返回。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier)。

## 函数原型

所属类型：[`asc::std::barrier`](barrier.md)。

```cpp
void wait(arrival_token&& token) const;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `token` | 输入 | 同一屏障的有效到达令牌，以右值传入；等待该令牌关联的阶段完成。 |

## 返回值说明

无返回值。

## 约束说明

- 令牌必须由同一个barrier的arrive操作取得，并关联当前或紧前一个有效阶段；不得使用其他屏障的令牌或跨越有效阶段的旧令牌。barrier对象在等待返回前须保持有效。

若本阶段仍有到达数尚未登记，负责登记这些到达的线程必须有机会运行，否则调用会一直等待。若阶段已经完成，直接返回。

## 调用示例

以一个线程块中的一个 SIMT 线程执行。out 指向可容纳 4 个 int 的全局内存。storage 是与 out 分开的、可容纳 256 字节且满足 gate 对齐要求的 GM。回调将偏移 128 字节处的计数加一。wait 是 const 成员，其参数类型为 arrival_token&&。当前阶段尚缺一次时立刻等待，会让这个唯一线程无法完成后续到达。因此先完成第二次 arrive，再等待刚结束阶段的令牌；等待不会额外增加到达数。预期写入 `[0, 1, 1, 2]`。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

struct count_phase {
    int* completed;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept { ++*completed; }
};

extern "C" __global__ void example_barrier_barrier_wait(int* out, void* storage)
{
    using gate = s::barrier<count_phase>;
    static_assert(sizeof(gate) <= 128);
    auto* completed = ::new (static_cast<unsigned char*>(storage) + 128) int{0};
    auto* b = ::new (storage) gate(2, count_phase{completed});
    const gate& observer = *b;
    auto pending = b->arrive();
    out[0] = *completed;
    auto last = b->arrive();
    observer.wait(s::move(pending));
    out[1] = *completed;
    observer.wait(s::move(last));
    out[2] = *completed;
    auto next = b->arrive(2);
    observer.wait(s::move(next));
    out[3] = *completed;
    b->~gate();
}
```

独立反例预期编译失败。命名变量 token 作为表达式是左值，无法直接绑定 wait 的右值引用参数。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

extern "C" __global__ void rejected_example_barrier_barrier_wait(int* out, void* storage)
{
    using gate = s::barrier<>;
    auto* b = ::new (storage) gate(1);
    auto token = b->arrive();
    b->wait(token);
}
```

## 关联API

- [`asc::std::barrier`](barrier.md)
- [本头文件的接口列表](asc_std_barrier.md)
