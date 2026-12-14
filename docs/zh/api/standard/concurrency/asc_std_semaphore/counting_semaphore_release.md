# asc::std::counting_semaphore::release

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

头文件为 `<asc/std/semaphore>`。

`asc::std::counting_semaphore::release`增加指定数量的信号量许可，并使可推进的等待者继续执行。

标准语义参考：[cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore)。

## 函数原型

所属类型：[`asc::std::counting_semaphore`](counting_semaphore.md)。

```cpp
void release(long long update = 1) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `update` | 输入 | long long 类型的非负许可数量。零表示不增加许可；增加后的计数不能超过 max()。 |

## 返回值说明

无返回值。

## 约束说明

在 950PR 上，一个线程先在对齐的全局内存中构造对象，其他 SIMT 线程才能使用它。待所有线程使用完毕，再析构对象。Host 可使用普通内存，AI Core SIMD 无法构造此对象。

## 调用示例

### SIMT 编程：按批次发布就绪的分块

线程 0 将三个分块的结果暂存在独立槽位。空批次发布 0，单元素批次用默认增量，最后一批发布 2，计数不超过 3。线程 1 到 3 各消费一份许可。输入 [4,6,8] 输出 [8,12,16]。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::counting_semaphore<3>)` 与 `alignof(asc::std::counting_semaphore<3>)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void publish_pending_tiles(const int* input, int* output, int* partials, void* storage)
{
    using Slots = asc::std::counting_semaphore<3>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Slots(0);
    }
    asc_syncthreads();
    auto* slots = static_cast<Slots*>(storage);
    if (lane == 0) {
        slots->release(0);
        partials[0] = 2 * input[0];
        slots->release();
        partials[1] = 2 * input[1];
        partials[2] = 2 * input[2];
        slots->release(2);
    }
    asc_syncthreads();
    if (lane >= 1 && lane <= 3) {
        slots->acquire();
        output[lane - 1] = partials[lane - 1];
    }
    asc_syncthreads();
    if (lane == 0) {
        slots->~Slots();
    }
}
```

## 关联API

- [`asc::std::counting_semaphore`](counting_semaphore.md)
- [本头文件的接口列表](asc_std_semaphore.md)
