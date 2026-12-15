# `asc::indexed_value::value`

## 产品支持情况

C++17 / C++20。

## 功能说明

保存选中的极值。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
T value;
```

## 约束说明

`rounded_cast<To>(value)` 默认舍入到最近偶数，例如 2.5 和 3.5 转为整数分别得到 2 和 4。`R` 仅在浮点转整数时选择舍入方式。定向舍入调用 CANN 的单精度 SIMT 数学函数，使用 `float` 输入以保留源精度。调用方须保证输入有限且舍入或截断后的值能由目标整数表示；NaN、无穷和越界输入没有饱和或错误返回。寄存器与 UB 的 `vector_cast` 均默认 `nearest_even`、`none`（不饱和）。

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
    return peaks[row].value;
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/indexed_value.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
