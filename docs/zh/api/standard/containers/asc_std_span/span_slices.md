# asc::std::span::first, last, subspan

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

first 返回前缀、last 返回后缀、subspan 自给定偏移开始。三者产生视图，继续使用原元素存储。

## 声明

```cpp
template<size_t Count> constexpr span<T, Count> first() const noexcept;
constexpr span<T, dynamic_extent> first(size_type count) const noexcept;
template<size_t Count> constexpr span<T, Count> last() const noexcept;
constexpr span<T, dynamic_extent> last(size_type count) const noexcept;
template<size_t Offset, size_t Count = dynamic_extent> constexpr auto subspan() const noexcept;
constexpr span<T, dynamic_extent> subspan(size_type offset, size_type count = dynamic_extent) const noexcept;
```

## 约束说明

Count 是元素数，Offset 是从首元素起的偏移。要求 offset ≤ size()；显式长度最多为 size()−offset。省略长度时取剩余整个后缀。模板 subspan 的静态长度为显式 Count；若省略 Count 且来源长度 N 固定，结果长度为 N−Offset；若两者均动态则结果长度也动态。设备上须在调用前检查运行时边界。

## 调用示例

### SIMD 编程

输入每行有 24 个 unsigned，前后各 8 个是邻块边界，输出只保留中间 8 个。每个核用 subspan<8, 8>() 取得编译期已知长度的行内区间并搬出。两行依次存放 0…23 和 24…47 时，输出为 8…15 和 32…39。

一行启动一个向量核，count 为输出行数。输入、输出使用独立且 32 字节对齐的 GM 缓冲区。

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

__global__ __vector__ void strip_tile_halos(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    asc::std::span<__gm__ unsigned, 24> padded(input + 24 * row, 24);
    auto src = padded.subspan<8, 8>();
    __ubuf__ unsigned staging[8];
    asc::std::span<__ubuf__ unsigned, 8> buffer(staging, 8);
    asc_copy_gm2ub(buffer.data(), src.data(), buffer.size_bytes());
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, buffer.data(), buffer.size_bytes());
    asc_sync();
}
```

### SIMT 编程

每个线程处理四个无符号采样点。第一项是下界，最后一项是上界，中间两项是待裁剪的采样值；输入保证下界不大于上界。first、last 取得边界，运行时 subspan 取出中间区间。输入 [2, 1, 9, 7, 0, 3, 4, 8] 时，两组输出分别是 [2, 7]、[3, 4]。

使用一维网格，线程数至少为 `count`。输入输出缓冲区独立，分别容纳上述各组的全部元素。

```cpp
#include <asc/std/span>

__global__ void trim_sample_groups(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::span<const unsigned, 4> group(input + 4 * i, 4);
    const auto lower = group.first<1>().front();
    const auto upper = group.last(1).front();
    const auto samples = group.subspan(1, 2);
    for (unsigned j = 0; j < samples.size(); ++j) {
        const unsigned value = samples[j];
        output[2 * i + j] = value < lower ? lower : (value > upper ? upper : value);
    }
}
```

对于视图 `v`，已知长度时可写 `v.first<2>()`、`v.last<2>()`、`v.subspan<1, 2>()`，结果为固定长度。运行时写法 `v.first(n)`、`v.last(n)`、`v.subspan(offset, n)` 返回动态长度视图。省略末尾长度时，`v.subspan<Offset>()` 或 `v.subspan(offset)` 取至原区间末尾；偏移恰等于长度时得到空视图。

## 关联API

- [asc::std::span](span.md)
- [本头文件的接口列表](asc_std_span.md)
