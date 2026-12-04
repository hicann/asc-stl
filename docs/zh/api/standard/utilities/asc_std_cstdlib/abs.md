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

整数幅值须能用原类型表示。long double 重载仅在启用该类型的 Host 配置中声明。

## 调用示例

`out` 指向全局内存，可写入 5 个 `int`。前三项分别调用 int、long、long long 重载。后两项核对 float 与编译期 double 的绝对值。预期写入 `[3, 1, 1, 1, 1]`。

```cpp
#include <asc/std/cstdlib>

namespace s = asc::std;

constexpr bool double_abs_ok = s::abs(-2.5) == 2.5;

extern "C" __global__ __vector__ void example_cstdlib_abs(__gm__ int* out)
{
    out[0] = s::abs(-3);
    out[1] = s::abs(-4L) == 4L;
    out[2] = s::abs(-5LL) == 5LL;
    out[3] = s::abs(-1.5f) == 1.5f;
    out[4] = double_abs_ok;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdlib.md)
