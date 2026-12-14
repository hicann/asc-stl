# asc::std::asinh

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

`asc::std::asinh`计算反双曲正弦值；Device侧适用范围以本页float与执行位置约束为准。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自C++17起提供。执行位置限定按下列原型分别说明；执行位置宏已省略。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] constexpr float asinh(
    float value) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。以下constexpr适用于Host；Device声明不带constexpr，调用在运行期执行。

### 原型2

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
[[nodiscard]] constexpr Tp asinh(
    Tp value) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。以下constexpr适用于Host；Device声明不带constexpr，调用在运行期执行。扩展浮点模板仅在对应类型可用时参与；half、bfloat16及所支持FP8的数值调用用于AI Core SIMT编程。

### 原型3

```cpp
namespace asc::std {
[[nodiscard]] constexpr double asinh(double value) noexcept;
}
```

可用位置：Host。

### 原型4

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double asinh(long double value) noexcept;
}
```

可用位置：Host。long double相关重载要求Host启用该类型支持。

### 原型5

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
[[nodiscard]] constexpr double asinh(Tp value) noexcept;
}
```

可用位置：Host。

### 原型6

```cpp
namespace asc::std {
template <class T>
[[nodiscard]] complex<T> asinh(const complex<T>& value) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。此复数重载需要包含`<asc/std/complex>`，ASC复数成分当前仅支持float。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Tp` | 数值类型；须满足对应原型中的整数、浮点或混合算术选择条件。 |
| `T` | 复数成分类型；ASC复数当前只支持float。 |

未命名的默认int模板形参用于重载选择，调用方无需提供。

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待计算反双曲正弦的复数操作数。 |

## 返回值说明

返回类型按各原型确定（`float`、`Tp`、`double`、`long double`、`complex<T>`）。返回反双曲正弦。

## 约束说明

- AI Core SIMT编程的当前后端有限输入范围为|x| <= 65504；超出范围的精度和异常行为不作保证。Host不受此Device后端限制。

- 扩展类型是否可实例化取决于目标类型支持；普通超越函数以float计算再转换回原格式，整数舍入和相邻数的规则见本页专门说明。

- 提供float重载和标准 *f别名。
- 标量精度与执行位置按各原型确定；复数输入仅支持`complex<float>`。
- 接口可用性取决于相应的float数学能力。

## 调用示例

### SIMT 编程：压缩带符号谱幅度

每个 SIMT 线程处理一项记录。 输入示例 [-2, 0, 2]，输出约为 [-1.4436, 0, 1.4436]。

```cpp
#include <asc/std/cmath>

__global__ void calculate_asinh(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    output[i] = static_cast<T>(asc::std::asinh(x));
}
```

### SIMT 编程：求复频率响应的 asinh 变换

输入按实部、虚部交错存储。每个线程处理一个频点，写回变换后的实部和虚部。

```cpp
#include <asc/std/cmath>
#include <asc/std/complex>

__global__ void transform_iq_asinh(const float* input, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::complex<float> z(input[2 * i], input[2 * i + 1]);
    const auto result = asc::std::asinh(z);
    output[2 * i] = result.real();
    output[2 * i + 1] = result.imag();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
