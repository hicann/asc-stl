# asc::std::exp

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

头文件路径为：`<asc/std/cmath>`、`<asc/std/complex>`。

`asc::std::exp`计算自然指数；Device侧适用范围以本页float与执行位置约束为准。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自C++17起提供。执行位置限定按下列原型分别说明；执行位置宏已省略。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] constexpr float exp(
    float value) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。以下constexpr适用于Host；Device声明不带constexpr，调用在运行期执行。

### 原型2

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<__expo_supported_extended_v<Tp>, int> = 0>
[[nodiscard]] constexpr Tp exp(Tp value) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。以下constexpr适用于Host；Device声明不带constexpr，调用在运行期执行。

### 原型3

```cpp
namespace asc::std {
[[nodiscard]] constexpr double exp(double value) noexcept;
}
```

可用位置：Host。

### 原型4

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double exp(long double value) noexcept;
}
```

可用位置：Host。long double相关重载要求Host启用该类型支持。

### 原型5

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
[[nodiscard]] constexpr double exp(Tp value) noexcept;
}
```

可用位置：Host。

### 原型6

```cpp
namespace asc::std {
template <class T>
[[nodiscard]] complex<T> exp(const complex<T>& value) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。此复数重载需要包含`<asc/std/complex>`，ASC复数成分当前仅支持float。

### 原型7

```cpp
namespace asc::std {
template <>
[[nodiscard]] complex<float> exp(const complex<float>& value) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。此复数重载需要包含`<asc/std/complex>`，ASC复数成分当前仅支持float。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Tp` | 数值类型；须满足对应原型中的整数、浮点或混合算术选择条件。指数与缩放族的扩展浮点选择仅接受可用的half和bfloat16，不接受FP8。 |
| `T` | 复数成分类型；ASC复数当前只支持float。指数与缩放族的扩展浮点选择仅接受可用的half和bfloat16，不接受FP8。 |

未命名的默认int模板形参用于重载选择，调用方无需提供。

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 以e为底的复数指数运算的复数操作数。 |

## 返回值说明

返回类型按各原型确定（`float`、`Tp`、`double`、`long double`、`complex<T>`、`complex<float>`）。返回以e为底的指数值。

## 约束说明

- 指数和缩放族的扩展浮点模板仅接受half和bfloat16；FP8未提供该族扩展重载。

- Host遵循系统数学库的次正规数行为；AI Core SIMT编程后端可能将次正规结果刷新为零，不能把Host的下溢边界直接用于Device结果。

- 标量精度与执行位置按各原型确定；复数输入仅支持`complex<float>`。
- 接口可用性取决于相应的float数学能力。

## 调用示例

### SIMT 编程：从最大值已平移的 logits 求权重

每个 SIMT 线程处理一项记录。 输入示例 [-2, -1, 0]，输出约为 [0.13534, 0.36788, 1]。

```cpp
#include <asc/std/cmath>

__global__ void calculate_exp(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    output[i] = static_cast<T>(asc::std::exp(x));
}
```

### SIMT 编程：生成复传播因子

输入按实部、虚部交错存储。每个线程处理一个频点，写回变换后的实部和虚部。

```cpp
#include <asc/std/cmath>
#include <asc/std/complex>

__global__ void transform_iq_exp(const float* input, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::complex<float> z(input[2 * i], input[2 * i + 1]);
    const auto result = asc::std::exp(z);
    output[2 * i] = result.real();
    output[2 * i + 1] = result.imag();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
