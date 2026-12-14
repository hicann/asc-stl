# asc::std::dynamic_extent, asc::std::span::extent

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

dynamic_extent 是动态长度标记；extent 是视图类型的静态成员。动态视图的真实长度由每个对象的 size() 提供。

## 声明

```cpp
namespace asc::std {
inline constexpr size_t dynamic_extent = static_cast<size_t>(-1);
}

// span<T, Extent>
static constexpr size_type extent = Extent;
// span<T, dynamic_extent>
static constexpr size_type extent = dynamic_extent;

// Implicit special members of both specializations
constexpr span(const span&) noexcept = default;
constexpr span(span&&) noexcept = default;
constexpr span& operator=(const span&) noexcept = default;
constexpr span& operator=(span&&) noexcept = default;
```

## 约束说明

模板的 Extent=0 表示固定为空。dynamic_extent 为 size_t 的最大值，不能将这个标记当作所指内存的元素数。复制视图或者给视图赋值会复制地址及其长度信息，原有数组决定元素寿命。

## 调用示例

### SIMD 编程

将 count 个连续的 unsigned 搬到输出，核号决定起点，每核最多搬 8 项。dynamic_extent 表示视图的实际长度由构造参数决定；末核把剩余的元素数乘 sizeof(unsigned) 后交给支持字节长度的搬运接口。输入 1…11 时，第 0 核复制 1…8，第 1 核只复制 9…11。启动能覆盖 count 个元素的核数，即向上取整 count/8。

输入和输出是独立、32 字节对齐的 GM 缓冲区，各至少容纳 count 个元素。执行到尾块时只写有效字节。

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_partial_tile(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    constexpr unsigned width = 8;
    const auto offset = static_cast<asc::std::size_t>(block_idx) * width;
    if (offset >= count) {
        return;
    }
    const unsigned remaining = count - offset;
    const unsigned length = remaining < width ? remaining : width;
    asc::std::span<__gm__ unsigned, asc::std::dynamic_extent> tile(input + offset, length);
    __ubuf__ unsigned staging[width];
    asc_copy_gm2ub_align(staging, tile.data(), tile.size_bytes());
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + offset, staging, tile.size_bytes());
    asc_sync();
}
```

### SIMT 编程

每组输入有一个有效长度和四个采样槽位。一个线程读取一组，把有效长度截到 4 后构造动态 span，遍历有效前缀求和。长度为 0 时和为 0。输入两组 [2, 3, 5, 9, 9]、[0, 8, 7, 6, 5]，输出 [8, 0]。求和使用 unsigned 运算。

使用一维网格，线程数至少为 `count`。输入输出缓冲区独立，分别容纳上述各组的全部元素。

```cpp
#include <asc/std/span>

__global__ void sum_valid_samples(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned* record = input + 5 * i;
    const unsigned length = record[0] < 4 ? record[0] : 4;
    const asc::std::span<const unsigned, asc::std::dynamic_extent> values(record + 1, length);
    unsigned sum = 0;
    for (unsigned v : values) {
        sum += v;
    }
    output[i] = sum;
}
```

## 关联API

- [asc::std::span](span.md)
- [本头文件的接口列表](asc_std_span.md)
