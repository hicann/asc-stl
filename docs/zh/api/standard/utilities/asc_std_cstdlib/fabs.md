# asc::std::fabs, asc::std::fabsf, asc::std::fabsl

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

包含 `<asc/std/cstdlib>` 即可使用 `fabs`、`fabsf` 计算浮点数的绝对值。

## 函数原型

```cpp
namespace asc::std {
template<class T, enable_if_t<__is_extended_arithmetic_v<T>, int> = 0>
[[nodiscard]] constexpr auto fabs(T x) noexcept;
[[nodiscard]] constexpr float fabsf(float x) noexcept;
#if CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE()
[[nodiscard]] constexpr long double fabsl(long double x) noexcept;
#endif
}
```

## 参数说明

`x` 是待求绝对值的数。`fabsf` 接受 `float`。`fabs` 从实参推断类型，除了 `float` 和 `double`，也接受本库已支持的扩展浮点类型。启用 `long double` 的 Host 还提供 `fabsl(long double)`。

## 返回值说明

浮点结果具有输入类型。Host 上整数参数的 fabs 返回 double。

## 约束说明

设备编译器拒绝 `fabs` 的整数实参，因为该形式的结果要扩宽为 `double`。对 `int`、`long` 或 `long long`，可用返回相同整数类型的 `abs`。

## 调用示例

### SIMT · 按浮点残差筛选异常值

残差以四分之一为存储单位，先转为浮点，再比较幅度是否超过 1.5。每线程处理一项，`[-7,-6,6,9]` 得到 `[1,0,0,1]`。

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void flag_outlier_residuals(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const float residual = static_cast<float>(input[i]) * 0.25f;
    output[i] = asc::std::fabs(residual) > 1.5f;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdlib.md)
