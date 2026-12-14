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

### SIMT 编程：短数据流结束后退出后续阶段

线程 1 只有一项，写入后到达并退出。线程 0 在首阶段合并两路输入，下一阶段独自处理第二项。输入 [5,2,9] 输出 [7,9]。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::barrier<>)` 与 `alignof(asc::std::barrier<>)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

#include <asc/std/utility>

__global__ void finish_short_stream(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(2);
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    if (lane == 1) {
        partials[0] = input[1];
        gate->arrive_and_drop();
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->arrive_and_wait();
        output[0] = input[0] + partials[0];
        gate->arrive_and_wait();
        output[1] = input[2];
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
