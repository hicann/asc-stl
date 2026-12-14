# asc::std::ranges::enable_borrowed_range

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

`span` 被登记为借用范围，所以销毁视图对象本身不会使从它取得的迭代器失效；底层数组仍须存活。

标准语义参考：[cppreference `span`](https://en.cppreference.com/w/cpp/header/span)。

## 声明

```cpp
namespace asc::std::ranges {
template<class T, size_t Extent>
inline constexpr bool enable_borrowed_range<asc::std::span<T, Extent>> = true;
} // namespace asc::std::ranges
```

## 约束说明

模板参数 `T` 是元素类型。`Extent` 可取固定元素个数或 `dynamic_extent`。在本库中，C++17 和 C++20 均可查询这一布尔常量。

## 调用示例

### SIMD 编程

每行有 8 个头部字段和 8 个有效载荷元素。辅助函数按值接收临时的 GM 载荷视图，在编译期确认视图可借用，再返回其起始指针。临时视图在本语句结束后销毁，GM 输入保持有效，核可以继续从指针搬运。两行输入 0…31 时，输出为 8…15 和 24…31。

一行启动一个向量核，count 为输出行数。输入、输出使用独立且 32 字节对齐的 GM 缓冲区。

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

template <class Range>
CANN_ASC_STL_API auto borrowed_start(Range range)
{
    static_assert(asc::std::ranges::enable_borrowed_range<Range>);
    return range.begin();
}

__global__ __vector__ void borrow_payload(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    asc::std::span<__gm__ unsigned, 16> record(input + 16 * row, 16);
    auto payload = borrowed_start(record.last<8>());
    __ubuf__ unsigned staging[8];
    asc_copy_gm2ub(staging, payload, sizeof(staging));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, staging, sizeof(staging));
    asc_sync();
}
```

### SIMT 编程

每个线程从三个通道中选最大值并写出其下标，相等时选第一项。辅助函数只为已登记的可借用范围返回迭代器。临时 span 调用后销毁，迭代器仍指向 Kernel 输入。像素 (1, 3, 2)、(8, 8, 4) 得到下标 [1, 0]。

使用一维网格，线程数至少为 `count`。输入输出缓冲区独立，分别容纳上述各组的全部元素。

```cpp
#include <asc/std/span>

template <class Range>
CANN_ASC_STL_API auto peak_position(Range range)
{
    static_assert(asc::std::ranges::enable_borrowed_range<Range>);
    auto best = range.begin();
    for (auto it = range.begin() + 1; it != range.end(); ++it) {
        if (*best < *it) {
            best = it;
        }
    }
    return best;
}

__global__ void select_peak_index(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned* first = input + 3 * i;
    const unsigned* peak = peak_position(asc::std::span<const unsigned, 3>(first, 3));
    output[i] = static_cast<unsigned>(peak - first);
}
```

## 关联API

- [本头文件的接口列表](asc_std_span.md)
