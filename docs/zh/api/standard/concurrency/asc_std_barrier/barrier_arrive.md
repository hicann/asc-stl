# asc::std::barrier::arrive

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

`asc::std::barrier::arrive`登记当前参与者到达同步阶段并标识本次到达所属的阶段，可移动给同一屏障的 `wait`。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier)。

## 函数原型

所属类型：[`asc::std::barrier`](barrier.md)。

```cpp
arrival_token arrive(long long update = 1);
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `update` | 输入 | 本次登记的到达数量，类型为 long long，默认 1。必须大于 0 且不超过本阶段尚待登记的数量。先前一次 `arrive_and_drop()` 在本阶段已登记一次到达，并把后续阶段的预期数减一。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `arrival_token` | 标识本次到达所属的阶段，可移动给同一屏障的 `wait`。 |

## 约束说明

此调用登记到达后即返回令牌。如果本次登记使剩余计数降为零，先执行阶段回调，再返回令牌。

计数范围与阶段约束见[C++ 标准草案的 barrier 约束](https://eel.is/c++draft/thread.barrier.class)。

## 调用示例

### SIMT 编程：按已处理分片数报告到达

线程 0 负责两个分片，调用 arrive(2)。线程 1 负责最后一个分片，使用默认增量。三个逻辑分片全部到达后，线程 1 写出总和。输入 [2,6,5] 输出 13。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::barrier<>)` 与 `alignof(asc::std::barrier<>)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

#include <asc/std/utility>

__global__ void merge_three_stripes(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(3);
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    if (lane == 0) {
        partials[0] = input[0] + input[1];
        gate->arrive(2);
    }
    asc_syncthreads();
    if (lane == 1) {
        auto done = gate->arrive();
        gate->wait(asc::std::move(done));
        output[0] = partials[0] + input[2];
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
