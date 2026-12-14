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

### SIMT 编程：等待相邻分块的峰值

线程 1 先发布右半块峰值并到达。线程 0 获取自己的令牌，计算左半块峰值，再通过同一屏障的常量引用等待后合并二者。输入 [5,3,2,8] 输出 8。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::barrier<>)` 与 `alignof(asc::std::barrier<>)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

#include <asc/std/utility>

__global__ void wait_for_neighbor_peak(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(2);
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    if (lane == 1) {
        partials[0] = input[2] > input[3] ? input[2] : input[3];
        gate->arrive();
    }
    asc_syncthreads();
    if (lane == 0) {
        auto token = gate->arrive();
        const int peak = input[0] > input[1] ? input[0] : input[1];
        const Gate& phase = *gate;
        phase.wait(asc::std::move(token));
        output[0] = peak > partials[0] ? peak : partials[0];
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->~Gate();
    }
}
```

wait 需要右值令牌，以下传入左值的示例应编译失败。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

extern "C" __global__ void rejected_example_barrier_barrier_wait(int* out, void* storage)
{
    using gate = asc::std::barrier<>;
    auto* b = ::new (storage) gate(1);
    auto token = b->arrive();
    b->wait(token);
}
```

## 关联API

- [`asc::std::barrier`](barrier.md)
- [本头文件的接口列表](asc_std_barrier.md)
