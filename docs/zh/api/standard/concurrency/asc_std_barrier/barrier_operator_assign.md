# asc::std::barrier::operator=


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

barrier 显式删除拷贝赋值运算符。到达计数、阶段和回调都属于同一屏障对象。共享同一阶段的线程应传递该对象的指针或引用。

## 声明

```cpp
barrier& operator=(const barrier&) = delete;
```

## 约束说明

删除拷贝操作也阻止隐式生成移动操作。即使源对象没有等待者，赋值仍是编译错误。

## 调用示例

### SIMT 编程：两个分块阶段共用同一屏障

用静态断言检查屏障的复制和移动限制。线程 0 通过原对象的引用依次完成两个分块阶段，将每项加一。输入 [5,11] 输出 [6,12]。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::barrier<>)` 与 `alignof(asc::std::barrier<>)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

#include <asc/std/type_traits>
#include <asc/std/utility>

__global__ void share_phase_reference(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(1);
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    static_assert(!asc::std::is_copy_constructible_v<Gate> && !asc::std::is_move_constructible_v<Gate>);
    static_assert(!asc::std::is_copy_assignable_v<Gate> && !asc::std::is_move_assignable_v<Gate>);
    if (lane == 0) {
        Gate& shared = *gate;
        for (unsigned tile = 0; tile < 2; ++tile) {
            shared.arrive_and_wait();
            output[tile] = input[tile] + 1;
        }
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->~Gate();
    }
}
```

复制赋值被删除，以下示例应编译失败。

```cpp
#include <asc/std/barrier>

extern "C" __global__ void rejected_example_barrier_barrier_operator_assign(int* out, void* storage)
{
    using gate = asc::std::barrier<>;
    auto* gates = static_cast<gate*>(storage);
    gates[0] = gates[1];
}
```

## 关联API

- [asc::std::barrier](barrier.md)
- [本头文件的接口列表](asc_std_barrier.md)
