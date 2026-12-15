# `asc::indexed_value::index`

## 产品支持情况

C++17 / C++20。

## 功能说明

保存极值在规约轴上的下标，从零开始。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
asc::std::size_t index;
```

## 约束说明

读写 UB 前须完成输入搬运，所有有效位置都应落在视图范围内。

## 调用示例

在 AIV 控制侧处理一个已经搬入 UB 的 tile。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ asc::indexed_value<float>* output,
    __ubuf__ const float* samples,
    unsigned n)
{
    auto dst = asc::std::span(output, 1u);
    auto src = asc::std::span(samples, n);
    return asc::argmax<float>(dst, src, 0, {});
}

__aicore__ inline auto read_peak(__ubuf__ const asc::indexed_value<float>* peaks, unsigned row)
{
    return peaks[row].index;
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/indexed_value.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
