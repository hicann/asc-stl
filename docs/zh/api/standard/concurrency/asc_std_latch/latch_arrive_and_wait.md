# asc::std::latch::arrive_and_wait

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

头文件为 `<asc/std/latch>`。

`asc::std::latch::arrive_and_wait`到达当前阶段并等待阶段完成。

标准语义参考：[cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch)。

## 函数原型

所属类型：[`asc::std::latch`](latch.md)。

```cpp
void arrive_and_wait(ptrdiff_t update = 1) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `update` | 输入 | 本次到达（计数减少）的数量，须为非负数且不超过剩余计数；随后阻塞等待计数归零。 |

## 返回值说明

无返回值。

## 约束说明

在 950PR 上，一个线程先在对齐的全局内存中构造对象，其他 SIMT 线程才能使用它。待所有线程使用完毕，再析构对象。Host 可使用普通内存，AI Core SIMD 无法构造此对象。

等待期间，负责扣除剩余计数的线程必须有机会执行。单线程示例先使条件成立，再等待。

## 调用示例

### SIMT 编程：报告最后一段并读取总能量

线程 0 计算前两个输入的平方和并报告两次到达，线程 1 计算第三个输入的平方，随后用默认更新量调用 `arrive_and_wait()`。最后一个到达者写出总能量。输入 `[2,3,4]` 输出 29。输入范围须使平方和可用 int 表示。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::latch)` 与 `alignof(asc::std::latch)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/latch>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void finish_energy_sum(const int* input, int* output, int* partials, void* storage)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) asc::std::latch(3);
    }
    asc_syncthreads();
    auto* gate = static_cast<asc::std::latch*>(storage);
    if (lane == 0) {
        partials[0] = input[0] * input[0] + input[1] * input[1];
        gate->count_down(2);
    }
    asc_syncthreads();
    if (lane == 1) {
        const int last = input[2] * input[2];
        gate->arrive_and_wait();
        output[0] = partials[0] + last;
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->~latch();
    }
}
```

## 关联API

- [`asc::std::latch`](latch.md)
- [本头文件的接口列表](asc_std_latch.md)
