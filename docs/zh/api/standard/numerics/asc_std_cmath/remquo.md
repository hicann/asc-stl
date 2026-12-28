# asc::std::remquo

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

`asc::std::remquo` 计算 IEEE 余数，并将商的带符号低位写入调用方提供的存储。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自 C++17 起提供。下列 `constexpr` 仅适用于 Host 声明，能否常量求值取决于编译器。原型省略执行位置宏。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] constexpr float remquo(float x, float y, int* quotient) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。

### 原型2

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
[[nodiscard]] constexpr Tp remquo(Tp x, Tp y, int* quotient) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。

### 原型3

```cpp
namespace asc::std {
[[nodiscard]] double remquo(double x, double y, int* quotient) noexcept;
}
```

可用位置：Host。

### 原型4

```cpp
namespace asc::std {
[[nodiscard]] long double remquo(long double x, long double y, int* quotient) noexcept;
}
```

可用位置：Host，需启用 `long double` 支持。

### 原型5

```cpp
namespace asc::std {
template <class X, class Y, enable_if_t<is_arithmetic_v<X> && is_arithmetic_v<Y>, int> = 0>
[[nodiscard]] auto remquo(X x, Y y, int* quotient) noexcept;
}
```

可用位置：Host。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Tp` | 两项输入共用的扩展浮点类型。 |
| `X` | `x` 的算术类型。 |
| `Y` | `y` 的算术类型。 |

未命名的默认模板参数用于重载选择，调用方无需提供。

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `x` | 输入 | IEEE余数运算的被除数（无量纲）。 |
| `y` | 输入 | IEEE余数运算的除数（无量纲，须非零；为0时返回NaN）。 |
| `quotient` | 输出 | 输出指针：写入带符号的商低位信息；至少保留3个低位，具体位数由后端决定，符号随商；存储由调用方提供。 |

## 返回值说明

返回 `x − n × y`，其中 `n` 是最接近 `x / y` 的整数，正好居中时选偶数。余数为零时保留 `x` 的符号。同型浮点重载返回输入类型。

Host 算术模板将整数视为 `double`。按共同精度计算并返回，任一参数为 `long double` 时返回 `long double`，否则有整数或 `double` 时返回 `double`，其余返回 `float`。

## 约束说明

- `quotient` 须指向可写的 `int`。正常结果写出商的符号和至少三个低位。开启 Host 断言时检查空指针。
- 扩展浮点重载仅在对应类型可用时参与。SIMT 的同型低精度重载以 `float` 计算并转回输入类型。
- 宽精度重载仅适用于纯 Host 编译。设备编译时，需要提升至 `double` 或 `long double` 的算术调用会被拒绝。若确认只需单精度，在纯 SIMT 中请显式将数值实参转换为 `float`。

## 调用示例

### SIMT 编程：分解以最近周期为中心的残差

每个 SIMT 线程处理一项记录。 输入示例 [-3.5, 0, 3.5]，输出约为 [0.5, 0, -0.5]。

```cpp
#include <asc/std/cmath>

__global__ void calculate_remquo(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    int quotient;
    output[i] = static_cast<T>(asc::std::remquo(x,T(2),&quotient));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
