# `asc::histogram`

## 产品支持情况

昇腾 950PR / 950DT，AIV SIMD。

## 功能说明

统计每个左闭右开区间的元素数，忽略范围外的输入。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T, class Count = asc::std::uint32_t>
__aicore__ execution_status histogram(asc::std::span<asc_stl_lib_simt_ubuf Count> counts, asc::std::span<asc_stl_lib_simt_ubuf const T> values, asc::std::span<asc_stl_lib_simt_ubuf const T> edges) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `counts` | 每个分箱一个计数位置。 |
| `values` | 提供输入元素的寄存器或视图。 |
| `edges` | 严格递增的分箱边界，长度比桶数多 1。 |

## 返回值说明

UB 重载返回 `execution_status`。`success()` 为真时可使用结果，失败时通过 `code()` 判断原因。边界少于两个、边界未严格递增、`counts.size()` 不等于 `edges.size() - 1` 或样本总数超过 `Count` 的最大值时，返回 `invalid_argument` 并保留原计数。其余情况下返回 `success`。

## 约束说明

`histogram(counts, values, edges)` 给出每个桶各自的样本数。`cumulative_histogram(counts, values, edges)` 从同一批原始样本重新分桶，然后将第 0 桶至当前桶的计数之和写入当前位置。两个函数都覆盖输出，可以独立调用。

例如，`bins` 是可写的 UB `uint32_t` 指针，`values` 和 `edges` 是只读的 UB `int` 视图。调用 `asc::histogram<int>({bins, 2}, values, edges)` 会使用默认计数类型；累计版本的调用方式相同。

## 调用示例

把亮度值按区间计数。edges=[0,2,4]、values=[0,1,2,4] 得到 [2,1]。

在 AIV 控制侧处理一个已经搬入 UB 的 tile。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ unsigned* output,
    __ubuf__ const float* samples,
    __ubuf__ const float* edges,
    unsigned bins,
    unsigned n)
{
    auto dst = asc::std::span(output, bins);
    auto src = asc::std::span(samples, n);
    return asc::histogram(dst, src, asc::std::span(edges, bins + 1));
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/statistics.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
