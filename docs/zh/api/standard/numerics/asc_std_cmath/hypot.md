# asc::std::hypot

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

头文件路径为：`<asc/std/cmath>`。

`asc::std::hypot`计算平方和的平方根；Device侧适用范围以本页float与执行位置约束为准。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自C++17起提供。执行位置限定按下列原型分别说明；执行位置宏已省略。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] constexpr float hypot(
    float x, float y) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。以下constexpr适用于Host；Device声明不带constexpr，调用在运行期执行。

### 原型2

```cpp
namespace asc::std {
[[nodiscard]] constexpr float hypot(
    float x, float y, float z) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。以下constexpr适用于Host；Device声明不带constexpr，调用在运行期执行。

### 原型3

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
[[nodiscard]] constexpr Tp hypot(
    Tp x, Tp y) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。以下constexpr适用于Host；Device声明不带constexpr，调用在运行期执行。扩展浮点模板仅在对应类型可用时参与；half、bfloat16及所支持FP8的数值调用用于AI Core SIMT编程。

### 原型4

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
[[nodiscard]] constexpr Tp hypot(
    Tp x, Tp y, Tp z) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。以下constexpr适用于Host；Device声明不带constexpr，调用在运行期执行。扩展浮点模板仅在对应类型可用时参与；half、bfloat16及所支持FP8的数值调用用于AI Core SIMT编程。

### 原型5

```cpp
namespace asc::std {
[[nodiscard]] constexpr double hypot(double x, double y) noexcept;
}
```

可用位置：Host。

### 原型6

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double hypot(long double x, long double y) noexcept;
}
```

可用位置：Host。long double相关重载要求Host启用该类型支持。

### 原型7

```cpp
namespace asc::std {
template <class Tp, class Up, ::asc::std::enable_if_t<is_arithmetic_v<Tp> && is_arithmetic_v<Up>, int> = 0>
[[nodiscard]] constexpr __promote_t<Tp, Up> hypot(Tp x, Up y) noexcept;
}
```

可用位置：Host。

### 原型8

```cpp
namespace asc::std {
[[nodiscard]] constexpr double hypot(double x, double y, double z) noexcept;
}
```

可用位置：Host。

### 原型9

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double hypot(
    long double x, long double y, long double z) noexcept;
}
```

可用位置：Host。long double相关重载要求Host启用该类型支持。

### 原型10

```cpp
namespace asc::std {
template <class Tp, class Up, class Vp,
    ::asc::std::enable_if_t<is_arithmetic_v<Tp> && is_arithmetic_v<Up> && is_arithmetic_v<Vp>, int> = 0>
[[nodiscard]] constexpr __promote_t<Tp, Up, Vp> hypot(Tp x, Up y, Vp z) noexcept;
}
```

可用位置：Host。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Tp` | 数值类型；须满足对应原型中的整数、浮点或混合算术选择条件。 |
| `Up` | 数值类型；须满足对应原型中的整数、浮点或混合算术选择条件。 |
| `Vp` | 数值类型；须满足对应原型中的整数、浮点或混合算术选择条件。 |

未命名的默认int模板形参用于重载选择，调用方无需提供。

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `x` | 输入 | 三维斜边sqrt(x^2 + y^2 + z^2)计算中x方向的边长（无量纲）。 |
| `y` | 输入 | 三维斜边sqrt(x^2 + y^2 + z^2)计算中y方向的边长（无量纲）。 |
| `z` | 输入 | 三维斜边sqrt(x^2 + y^2 + z^2)计算中z方向的边长（无量纲）。 |

## 返回值说明

返回类型按各原型确定（`float`、`Tp`、`double`、`long double`、`__promote_t<Tp, Up>`、`__promote_t<Tp, Up, Vp>`）。返回各输入平方和的平方根。

## 约束说明

- 扩展类型是否可实例化取决于目标类型支持；普通超越函数以float计算再转换回原格式，整数舍入和相邻数的规则见本页专门说明。

## 调用示例

### SIMT 编程：合成二维梯度幅值

每个 SIMT 线程处理一项记录。 输入示例 [0, 3, 4]，对应第二输入 [−1, 2, 1]，输出约为 [1, 3.6056, 4.1231]。

```cpp
#include <asc/std/cmath>

__global__ void calculate_hypot(const float* input, const float* reference, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    const T y = reference[i];
    output[i] = static_cast<T>(asc::std::hypot(x,y));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
