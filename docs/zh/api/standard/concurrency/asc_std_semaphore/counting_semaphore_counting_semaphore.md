# asc::std::counting_semaphore::counting_semaphore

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

在 `<asc/std/semaphore>` 中，构造函数建立指定初始许可数的对象。第一次访问前须由单个参与者完成初始化。

## 函数原型

AI Core SIMT 中需显式传入 initial。Host 可省略该参数，初值默认为 0。

```cpp
// AI Core SIMT
explicit counting_semaphore(long long initial) noexcept;

// Host
explicit counting_semaphore(long long initial = 0) noexcept;
```

## 参数说明

`initial` 为 long long，范围是闭区间 [0, max()]。模板的容量参数与构造时已有的许可数可以不同。

## 返回值说明

无返回值。

## 约束说明

在 950PR 上，一个线程先在对齐的全局内存中构造对象，其他 SIMT 线程才能使用它。待所有线程使用完毕，再析构对象。Host 可使用普通内存，AI Core SIMD 无法构造此对象。

## 调用示例

### SIMT 编程：用已就绪的分块数初始化许可

输入首项是已就绪的前缀长度，范围为 0 到 2，随后是两个分块的值。线程 0 按顺序尝试认领，在未就绪位置写 -1。输入 [2,8,13] 输出 [8,13]，输入 [0,8,13] 输出 [-1,-1]。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::counting_semaphore<2>)` 与 `alignof(asc::std::counting_semaphore<2>)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void admit_ready_tiles(const int* input, int* output, int* partials, void* storage)
{
    using Slots = asc::std::counting_semaphore<2>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Slots(input[0]);
    }
    asc_syncthreads();
    auto* slots = static_cast<Slots*>(storage);
    if (lane == 0) {
        for (unsigned tile = 0; tile < 2; ++tile) {
            output[tile] = slots->try_acquire() ? input[1 + tile] : -1;
        }
    }
    asc_syncthreads();
    if (lane == 0) {
        slots->~Slots();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_semaphore.md)
