# asc::std::abs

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

包含 `<asc/std/cstdlib>` 后可计算整数和浮点数的绝对值。

## 函数原型

```cpp
namespace asc::std {
constexpr int abs(int value) noexcept;
constexpr long abs(long value) noexcept;
constexpr long long abs(long long value) noexcept;
[[nodiscard]] constexpr float abs(float value) noexcept;
[[nodiscard]] constexpr double abs(double value) noexcept;
#if CANN_ASC_STL_DETAIL_HAS_LONG_DOUBLE()
[[nodiscard]] constexpr long double abs(long double value) noexcept;
#endif
}
```

## 参数说明

`value` 是待求绝对值的数。例如 `-3`、`-3L`、`-3LL` 分别选择 `int`、`long`、`long long` 重载。`-3.0f` 选择 `float`，`-3.0` 选择 `double`。启用相应类型的 Host 还可用 `-3.0L` 选择 `long double` 重载。

## 返回值说明

结果为输入类型的非负幅值。浮点版本清除符号位，负零得到正零，NaN 仍为 NaN。

## 约束说明

整数绝对值必须能用原类型表示。开启断言时，传入有符号最小值会触发诊断。 `long double` 重载仅在启用该类型的 Host 配置中声明。

## 调用示例

### SIMT · 计算有符号像素残差的幅度

输入是两张 8 位图像相减得到的整数残差，范围为 -255 到 255。每线程处理一项，`[-255,-2,0,17]` 得到 `[255,2,0,17]`。

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void pixel_errors(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = asc::std::abs(input[i]);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdlib.md)
