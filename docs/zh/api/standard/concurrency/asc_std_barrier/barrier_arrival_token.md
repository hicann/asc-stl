# asc::std::barrier::arrival_token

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

`asc::std::barrier::arrival_token`标识线程已到达的屏障阶段。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier)。

## 声明

所属类型：[`asc::std::barrier`](barrier.md)。

```cpp
class arrival_token;
```

当前实现只允许所属 barrier 从阶段编号创建令牌。下面是编译器隐式生成的公开成员；令牌可以复制、移动和赋值。

```cpp
arrival_token(const arrival_token&) = default;
arrival_token(arrival_token&&) = default;
arrival_token& operator=(const arrival_token&) = default;
arrival_token& operator=(arrival_token&&) = default;
```

## 约束说明

- 令牌必须由同一个barrier的arrive操作取得，并关联当前或紧前一个有效阶段；不得使用其他屏障的令牌或跨越有效阶段的旧令牌。barrier对象在等待返回前须保持有效。

复制或移动只会传递原阶段的标记，既不登记新的到达，也不延长该阶段的有效期。该实现不能默认构造令牌，也不能从一个整数直接构造令牌。示例从两个独立到达取得令牌，分别经过复制、移动、赋值后交给 wait。

## 调用示例

### SIMT 编程：用到达令牌交换相邻值

两个线程各写一个槽位，各自保存自己到达时取得的令牌，在所有到达都已发出后等待该阶段。输入 [9,4] 输出两项相邻差 [5,-5]。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::barrier<>)` 与 `alignof(asc::std::barrier<>)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

#include <asc/std/utility>

__global__ void stage_row_difference(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(2);
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    if (lane < 2) {
        partials[lane] = input[lane];
        Gate::arrival_token token = gate->arrive();
        gate->wait(asc::std::move(token));
        output[lane] = input[lane] - partials[1 - lane];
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
