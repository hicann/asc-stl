# 头文件asc/std/ccomplex

## 产品支持情况

本页的 Kernel 示例适用于 Ascend 950PR。

## 功能说明

在 C++17 和 C++20 中，包含本头文件即可使用 `<asc/std/complex>`。复数类型、成员和运算符均在该头文件中声明。

## 使用方式

```cpp
#include <asc/std/ccomplex>
```

## 约束说明

当前实现支持 `asc::std::complex<float>`。两个分量均为 `float`，省略的分量初始化为零。具体运算支持的设备执行方式见相应接口页。

## 调用示例

使用一个 AI Core。`out` 指向全局内存，可写入 8 个 `int`。无实参构造得到 0+0i，传一个 float 得到 −2+0i。两个 float 按实部、虚部的顺序给出 3+4i。其共轭为 3−4i，两者相乘得到 25+0i。把标量 2 放在乘号任一侧均得到 6+8i；最后两项分别读取实部和虚部。预期写入 `[1, -2, 0, -4, 25, 0, 6, 8]`。

```cpp
#include <asc/std/ccomplex>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ccomplex_asc_std_ccomplex(__gm__ int* out)
{
    using Complex = s::complex<float>;
    const Complex origin{};
    const Complex real_only(-2.0f);
    const Complex z(3.0f, 4.0f);
    const Complex conjugate = s::conj(z);
    const Complex product = z * conjugate;
    out[0] = origin.real() == 0.0f && origin.imag() == 0.0f;
    out[1] = static_cast<int>(real_only.real());
    out[2] = static_cast<int>(real_only.imag());
    out[3] = static_cast<int>(conjugate.imag());
    out[4] = static_cast<int>(product.real());
    out[5] = static_cast<int>(product.imag());
    out[6] = static_cast<int>((z * 2.0f).real());
    out[7] = static_cast<int>((2.0f * z).imag());
}
```

## 关联API

[复数构造](../asc_std_complex/complex_complex.md)、[共轭](../asc_std_complex/conj.md)、[乘法重载](../asc_std_complex/operator_dereference.md)、[完整接口列表](../asc_std_complex/asc_std_complex.md)
