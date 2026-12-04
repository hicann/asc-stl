# 头文件asc/std/ctgmath

## 产品支持情况

本页的 Kernel 示例适用于 Ascend 950PR。

## 功能说明

`<asc/std/ctgmath>` 同时包含 `<asc/std/cmath>` 和 `<asc/std/complex>`。实数和复数运算复用这两个头文件中的声明。C++17 和 C++20 均可使用该包含路径。

## 使用方式

```cpp
#include <asc/std/ctgmath>
```

## 约束说明

`abs(float)` 和 `abs(const complex<float>&)` 均返回 `float`。复数重载在设备上使用 SIMT 模式。`norm` 返回模的平方，`conj` 返回 `complex<float>` 类型的共轭值。

## 调用示例

使用一个 SIMT 线程。`out` 指向全局内存，可写入 7 个 `int`。对于 −2，`abs` 和 `norm` 分别得到 2 和 4。复数 3+4i 的模的平方为 25。两个 `conj` 调用分别得到 −2+0i、3−4i。最后把复数的模（5）四舍五入到整数。预期写入 `[2, 4, 25, -2, 0, -4, 5]`。

```cpp
#include <asc/std/ctgmath>

namespace s = asc::std;

extern "C" __global__ void example_ctgmath_asc_std_ctgmath(int* out)
{
    const float scalar = -2.0f;
    const s::complex<float> z(3.0f, 4.0f);
    const auto real_conjugate = s::conj(scalar);
    const auto complex_conjugate = s::conj(z);
    out[0] = static_cast<int>(s::abs(scalar));
    out[1] = static_cast<int>(s::norm(scalar));
    out[2] = static_cast<int>(s::norm(z));
    out[3] = static_cast<int>(real_conjugate.real());
    out[4] = static_cast<int>(real_conjugate.imag());
    out[5] = static_cast<int>(complex_conjugate.imag());
    out[6] = static_cast<int>(s::abs(z) + 0.5f);
}
```

## 关联API

[实数数学接口](../asc_std_cmath/asc_std_cmath.md)、[norm 重载](../asc_std_complex/norm.md)、[conj 重载](../asc_std_complex/conj.md)、[复数接口列表](../asc_std_complex/asc_std_complex.md)
