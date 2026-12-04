# asc::std::barrier::arrive_and_drop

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

`asc::std::barrier::arrive_and_drop`到达当前阶段并永久减少后续阶段的期望参与者数量。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier)。

## 函数原型

所属类型：[`asc::std::barrier`](barrier.md)。

```cpp
void arrive_and_drop();
```

## 参数说明

无参数。

## 返回值说明

无返回值。

## 约束说明

本次调用在当前阶段登记一次到达，同时使下一阶段及以后每个阶段的预期到达数减一。若本次到达使当前阶段完成，调用者会先运行回调。

若最后一名参与者退出且下一阶段的期望数降到零，结束使用并销毁屏障。此时不要再发起到达或等待。

## 调用示例

以一个线程块中的一个 SIMT 线程执行。out 指向可容纳 5 个 int 的全局内存。storage 是与 out 分开的、可容纳 256 字节且满足 gate 对齐要求的 GM。回调将偏移 128 字节处的计数加一。第一次 drop 为本阶段登记一次，同时把下一阶段的预期数从 3 降至 2。第二阶段先登记一次，再 drop 补足本阶段，因此第三阶段仅需一次到达。此例用单线程顺序模拟多个到达名额。预期写入 `[0, 1, 1, 2, 3]`。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

struct count_phase {
    int* completed;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept { ++*completed; }
};

extern "C" __global__ void example_barrier_barrier_arrive_and_drop(int* out, void* storage)
{
    using gate = s::barrier<count_phase>;
    static_assert(sizeof(gate) <= 128);
    auto* completed = ::new (static_cast<unsigned char*>(storage) + 128) int{0};
    auto* b = ::new (storage) gate(3, count_phase{completed});
    b->arrive_and_drop();
    out[0] = *completed;
    auto first = b->arrive(2);
    b->wait(s::move(first));
    out[1] = *completed;
    auto second = b->arrive();
    out[2] = *completed;
    b->arrive_and_drop();
    b->wait(s::move(second));
    out[3] = *completed;
    b->arrive_and_wait();
    out[4] = *completed;
    b->~gate();
}
```

## 关联API

- [`asc::std::barrier`](barrier.md)
- [本头文件的接口列表](asc_std_barrier.md)
