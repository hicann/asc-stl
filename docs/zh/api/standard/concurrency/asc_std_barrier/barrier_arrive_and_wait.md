# asc::std::barrier::arrive_and_wait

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

`asc::std::barrier::arrive_and_wait`到达当前阶段并等待阶段完成。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier)。

## 函数原型

所属类型：[`asc::std::barrier`](barrier.md)。

```cpp
void arrive_and_wait();
```

## 参数说明

无参数。

## 返回值说明

无返回值。

## 约束说明

此调用登记一次到达并等待当前阶段完成。若之后仍缺少到达，负责其余到达的线程必须有机会运行。只有一个线程时，调用前应只剩一次到达。

## 调用示例

以一个线程块中的一个 SIMT 线程执行。out 指向可容纳 5 个 int 的全局内存。storage 是与 out 分开的、可容纳 256 字节且满足 gate 对齐要求的 GM。回调将偏移 128 字节处的计数加一。arrive_and_wait 先登记一次到达，再等这一阶段完成。第一阶段已用 arrive 登记一次，第二阶段则由 drop 先登记一次，因此不会在单线程里等待未来的指令。第三阶段的预期数已降至 1。预期写入 `[0, 1, 1, 2, 3]`。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

struct count_phase {
    int* completed;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept { ++*completed; }
};

extern "C" __global__ void example_barrier_barrier_arrive_and_wait(int* out, void* storage)
{
    using gate = s::barrier<count_phase>;
    static_assert(sizeof(gate) <= 128);
    auto* completed = ::new (static_cast<unsigned char*>(storage) + 128) int{0};
    auto* b = ::new (storage) gate(2, count_phase{completed});
    auto first = b->arrive();
    out[0] = *completed;
    b->arrive_and_wait();
    out[1] = *completed;
    b->wait(s::move(first));
    b->arrive_and_drop();
    out[2] = *completed;
    b->arrive_and_wait();
    out[3] = *completed;
    b->arrive_and_wait();
    out[4] = *completed;
    b->~gate();
}
```

## 关联API

- [`asc::std::barrier`](barrier.md)
- [本头文件的接口列表](asc_std_barrier.md)
