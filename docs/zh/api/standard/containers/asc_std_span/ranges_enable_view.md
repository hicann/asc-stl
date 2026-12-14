# asc::std::ranges::enable_view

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

头文件路径为：`<asc/std/span>`。

固定长度和动态长度的 `span` 都被登记为视图。复制视图只复制指针及长度信息，不复制元素。

标准语义参考：[cppreference `span`](https://en.cppreference.com/w/cpp/header/span)。

## 声明

```cpp
namespace asc::std::ranges {
template<class T, size_t Extent>
inline constexpr bool enable_view<asc::std::span<T, Extent>> = true;
} // namespace asc::std::ranges
```

## 约束说明

模板参数 `T` 是元素类型。`Extent` 可取固定元素个数或 `dynamic_extent`。在本库中，C++17 和 C++20 均可查询这一布尔常量。

## 调用示例

### SIMD 编程

两个输入缓冲区在同一段 GM 中依次排列，每组有 count 行，每行 8 项。一个核复制第二组中的一行。取子行的辅助函数通过 enable_view 约束参数，将视图按值传递并返回其连续子视图。示例输入四行 0…31，count 为 2，输出两行 16…31。

一行启动一个向量核，count 为输出行数。输入、输出使用独立且 32 字节对齐的 GM 缓冲区。

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

template <class View>
CANN_ASC_STL_API auto row_view(View input, asc::std::size_t row)
{
    static_assert(asc::std::ranges::enable_view<View>);
    return input.subspan(row * 8, 8);
}

__global__ __vector__ void gather_second_bank(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    using GlobalView = asc::std::span<__gm__ unsigned>;
    GlobalView banks(input, static_cast<asc::std::size_t>(count) * 16);
    auto src = row_view(banks, row + count);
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

输入记录由三个采样值和一个保留位组成。每线程复制一条记录，再把输出中的保留位置零。清理函数按值接收可写视图，用 enable_view 约束视图型实参，改动直接反映在输出缓冲区。输入两条 [1, 2, 3, 9]、[4, 5, 6, 7] 得到 [1, 2, 3, 0]、[4, 5, 6, 0]。

使用一维网格，线程数至少为 `count`。输入输出缓冲区独立，分别容纳上述各组的全部元素。

```cpp
#include <asc/std/span>

template <class View>
CANN_ASC_STL_API void clear_reserved(View row)
{
    static_assert(asc::std::ranges::enable_view<View>);
    row.back() = 0;
}

__global__ void zero_separator(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::span<const unsigned, 4> src(input + 4 * i, 4);
    asc::std::span<unsigned, 4> dst(output + 4 * i, 4);
    for (unsigned j = 0; j < src.size(); ++j) {
        dst[j] = src[j];
    }
    clear_reserved(dst);
}
```

## 关联API

- [本头文件的接口列表](asc_std_span.md)
