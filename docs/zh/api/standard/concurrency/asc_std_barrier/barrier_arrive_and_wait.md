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

### SIMT 编程：分两阶段中心化输入

每个阶段线程 1 发布第二个样本并到达，线程 0 到达并等待后以整数运算计算第一个样本相对均值的偏差。输入 [6,10,15,5] 输出 [-2,5]。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::barrier<>)` 与 `alignof(asc::std::barrier<>)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

#include <asc/std/utility>

__global__ void normalize_pair_phases(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(2);
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    for (unsigned row = 0; row < 2; ++row) {
        if (lane == 1) {
            partials[0] = input[2 * row + 1];
            gate->arrive();
        }
        asc_syncthreads();
        if (lane == 0) {
            const int first = input[2 * row];
            gate->arrive_and_wait();
            output[row] = first - (first + partials[0]) / 2;
        }
        asc_syncthreads();
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->~Gate();
    }
}
```

## 关联API

- [`asc::std::barrier`](barrier.md)
- [本头文件的接口列表](asc_std_barrier.md)
