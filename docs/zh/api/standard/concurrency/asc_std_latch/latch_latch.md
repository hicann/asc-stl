# asc::std::latch::latch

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

`asc::std::latch::latch`按本页所列构造形态初始化`latch`对象。

标准语义参考：[cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch)。

## 函数原型

```cpp
constexpr explicit latch(ptrdiff_t expected) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `expected` | 输入 | 有符号 ptrdiff_t 初始计数，范围为 [0, max()]。零表示可以立即通过。 |

## 返回值说明

无返回值。

## 约束说明

在 950PR 上，一个线程先在对齐的全局内存中构造对象，其他 SIMT 线程才能使用它。待所有线程使用完毕，再析构对象。Host 可使用普通内存，AI Core SIMD 无法构造此对象。

## 调用示例

### SIMT 编程：用实际参与的通道数初始化

`channels` 在 0 至 4 之间。线程 0 用实际通道数初始化计数，恰好这么多个线程复制各自的通道贡献并到达。输入 `[4,6,2]`、通道数为 3 时输出 12；通道数为 0 时初始计数即为零，输出 0。临时数组至少能容纳四个整数。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::latch)` 与 `alignof(asc::std::latch)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/latch>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void sum_active_channels(const int* input, int* output, int* partials, void* storage, unsigned channels)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) asc::std::latch(channels);
    }
    asc_syncthreads();
    auto* gate = static_cast<asc::std::latch*>(storage);
    if (lane < channels) {
        partials[lane] = input[lane];
        gate->count_down();
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->wait();
        int total = 0;
        for (unsigned c = 0; c < channels; ++c) {
            total += partials[c];
        }
        output[0] = total;
        gate->~latch();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_latch.md)
