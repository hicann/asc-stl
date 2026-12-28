# asc::std::lerp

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

`asc::std::lerp` 按权重在两个端点之间进行线性插值，也可用于外推。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

`lerp` 从 C++20 起属于标准库。ASC-STL 在 C++17 中也提供相同的常量求值接口。原型省略执行位置宏。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] constexpr float lerp(float a, float b, float t) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。

### 原型2

```cpp
namespace asc::std {
[[nodiscard]] constexpr double lerp(double a, double b, double t) noexcept;
}
```

可用位置：Host。

### 原型3

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double lerp(long double a, long double b, long double t) noexcept;
}
```

可用位置：Host，需启用 `long double` 支持。

### 原型4

```cpp
namespace asc::std {
template <class X, class Y, class T,
    enable_if_t<is_arithmetic_v<X> && is_arithmetic_v<Y> && is_arithmetic_v<T>, int> = 0>
[[nodiscard]] constexpr auto lerp(X a, Y b, T t) noexcept;
}
```

可用位置：Host。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `X` | `a` 的算术类型。 |
| `Y` | `b` 的算术类型。 |
| `T` | `t` 的算术类型。 |

未命名的默认模板参数用于重载选择，调用方无需提供。

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `a` | 输入 | 线性插值的起点值（无量纲）。 |
| `b` | 输入 | 线性插值的终点值（无量纲）。 |
| `t` | 输入 | 插值权重（无量纲）；数学上为a + t * (b - a)，实现避免有限区间内异号大数差值溢出；t = 1时返回b，允许取[0, 1] 之外的值做外推。 |

## 返回值说明

返回插值结果。非模板重载返回与端点相同的类型。

Host 算术模板将整数视为 `double`。按共同精度计算并返回，任一参数为 `long double` 时返回 `long double`，否则有整数或 `double` 时返回 `double`，其余返回 `float`。

## 约束说明

- 两端点有限且权重在 [0, 1] 内时，结果有限并保持端点与单调性。外推可能溢出。
- 宽精度重载仅适用于纯 Host 编译。设备编译时，需要提升至 `double` 或 `long double` 的算术调用会被拒绝。若确认只需单精度，在纯 SIMT 中请显式将数值实参转换为 `float`。

## 调用示例

### SIMT 编程：对两个采样端点作线性插值

每个 SIMT 线程处理一项记录。 输入示例 [0, 2, 4]，对应第二输入 [−1, 2, 1]，输出约为 [-0.25, 2, 3.25]。

```cpp
#include <asc/std/cmath>

__global__ void calculate_lerp(const float* input, const float* reference, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    const T y = reference[i];
    output[i] = static_cast<T>(asc::std::lerp(x,y,T(0.25)));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
