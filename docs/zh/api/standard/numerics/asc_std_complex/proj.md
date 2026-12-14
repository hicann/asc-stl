# asc::std::proj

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

头文件路径为：`<asc/std/complex>`。

`asc::std::proj`把复数投影到黎曼球面。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `complex`](https://en.cppreference.com/w/cpp/header/complex)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class T> [[nodiscard]] complex<T> proj(T value) noexcept;
} // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
template<class T> [[nodiscard]] complex<T> proj(const complex<T>& value) noexcept;
} // namespace asc::std
```

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 实数输入的值类型，也是返回复数的成分类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待投影到黎曼球面的实数输入（按虚部为0的复数处理，无穷映射为 (+inf, 0)）。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 复数操作数的成分（实部与虚部）值类型，须为浮点类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待投影到黎曼球面的复数操作数（实部或虚部为inf时映射为 +inf实部与0虚部）。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `complex<T>` | 返回输入复数在黎曼球面上的投影值。 |
| 原型2 | `complex<T>` | 返回输入复数在黎曼球面上的投影值。 |

## 约束说明

- 仅提供页面声明的float或`complex<float>`运算。
- 接口可用性取决于相应的float数学能力。

## 调用示例

### SIMT 编程：投影复频谱

每个 SIMT 线程读一个由两个 float 组成的记录，将结果以相邻实部、虚部写回。 含无穷分量的输入投影到正实无穷，虚部为带原符号的零。

```cpp
#include <asc/std/complex>

__global__ void proj_per_sample(const float* iq, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * i];
    const float quadrature = iq[2 * i + 1];
    Complex x(in_phase, quadrature);
    const auto adjusted = asc::std::proj(x);
    output[2 * i] = adjusted.real();
    output[2 * i + 1] = adjusted.imag();
}
```

## 关联API

- [本头文件的接口列表](asc_std_complex.md)
