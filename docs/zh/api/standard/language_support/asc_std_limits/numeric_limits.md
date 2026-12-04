# asc::std::numeric_limits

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

头文件路径为：`<asc/std/limits>`。

`asc::std::numeric_limits`提供类型可表示范围、精度和数值特征。

标准语义参考：[cppreference `limits`](https://en.cppreference.com/w/cpp/header/limits)。

## 声明

```cpp
namespace asc::std {
template<class T> class numeric_limits;
template<class T> class numeric_limits<const T>;
template<class T> class numeric_limits<volatile T>;
template<class T> class numeric_limits<const volatile T>;
} // namespace asc::std
```

查询类型由模板参数 `T` 决定。下面是九个静态成员函数的声明，`type` 是去掉顶层 `const` 和 `volatile` 后的 `T`。例如，`numeric_limits<const int>::max()` 返回 `int`。

```cpp
static constexpr type min() noexcept;
static constexpr type max() noexcept;
static constexpr type lowest() noexcept;
static constexpr type epsilon() noexcept;
static constexpr type round_error() noexcept;
static constexpr type infinity() noexcept;
static constexpr type quiet_NaN() noexcept;
static constexpr type signaling_NaN() noexcept;
static constexpr type denorm_min() noexcept;
```

### 可查询的成员

`numeric_limits<T>` 的静态成员不需要构造对象或传入函数参数。代码中的 `type` 是本实现公开的底层类型别名。

| 成员 | 含义 |
| --- | --- |
| `is_specialized`, `is_signed`, `is_integer`, `is_exact`, `is_bounded`, `is_modulo` | 分别说明是否提供特化、能否表示负数、是否为整数、数值表示是否精确、范围是否有界、整数运算是否按模回绕。 |
| `min()`, `lowest()`, `max()` | 对整数，min 与 lowest 相同。对浮点数，min 是最小正的正规数，lowest 是最小的有限值，max 是最大的有限值。 |
| `radix`, `digits`, `digits10`, `max_digits10` | 表示基数、有效基数位数、能原样转入的十进制有效位数，以及把浮点值转为十进制后再读回所需的有效位数。 |
| `min_exponent`, `max_exponent`, `min_exponent10`, `max_exponent10` | 正规浮点数的指数边界。以基数表示时，最小正规值等于 radix 的 min_exponent−1 次方；最大有限值小于 radix 的 max_exponent 次方。 |
| `epsilon()`, `round_error()`, `round_style` | 1 到下一可表示值的间隔、以最低有效位为单位的舍入误差界和舍入方式。 |
| `has_infinity`, `has_quiet_NaN`, `has_signaling_NaN`, `infinity()`, `quiet_NaN()`, `signaling_NaN()` | 先查标志，再取对应的无穷或 NaN 值。示例只读取 NaN 位型，不对它们做浮点运算。 |
| `has_denorm`, `denorm_min()`, `has_denorm_loss`, `tinyness_before` | 次正规数支持状态、最小正次正规表示（浮点格式不支持时返回该格式的最小正值，整数返回 0）、是否报告精度损失，以及是否在舍入前检测下溢。 |
| `is_iec559`, `traps` | 是否遵从 IEC 60559 浮点表示，以及该类型是否报告可能触发陷阱的算术操作。 |

精度与指数常量的类型是 int，`has_denorm` 和 `round_style` 分别使用本头的两种枚举，其余属性标志均为 bool。

C++17 和 C++20 下，标准整数、bool、float、double、long double 及其 const/volatile 形式均可查询；未特化的用户类型返回默认属性。half、bfloat16_t、三种 FP8 格式（E4M3、E5M2、E8M0）仅在相应类型由编译配置启用时提供特化。__float128 的特化还要求受支持的 Host 工具链；950 设备编译不提供该类型。E4M3 没有无穷，E5M2 有无穷，E8M0 没有符号位。对 double 和 long double，可以在编译期取得元数据；在 950 AI Core 上展示范围函数时应在编译期完成计算。

## 约束说明

- 支持全部标准算术类型及其cv限定形式。

## 调用示例

单核调用时，`out` 至少容纳 27 个 `int`。模板参数决定查询哪种类型。float 的 min() 是最小正规正数，lowest() 是最负有限值。8 位 unsigned char 的上下限是 0 和 255。epsilon() 给出 1 与其后一个可表示数的间距。bool、int、unsigned char 和未特化的 sample 分别说明整数标志与默认值。float 的基数为 2，尾数精度为 24 位；十进制输入与往返精度分别为 6 和 9 位。指数界、次正规最小值、无穷及两种 NaN 均逐项读取。double 和 long double 的界限在编译期求值，Kernel 最后只写出整数判断。当工具链提供 half 时，最后一项读取其最大有限值并检查 16 位编码 0x7bff；其他配置改查 float 最大有限值的 32 位编码。预期写入 `[1, 0, 255, 1, 1, 1, 1, 0, 1, 2, 24, 6, 9, -125, 128, -37, 38, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/limits>
#include <asc/std/type_traits>
#include <asc/std/bit>

namespace s = asc::std;

namespace {
struct sample { int member; };
using D = s::numeric_limits<double>;
using L = s::numeric_limits<long double>;
constexpr bool double_bounds = D::min() > 0 && D::lowest() == -D::max() && D::epsilon() > 0;
constexpr bool long_double_bounds = L::min() > 0 && L::lowest() == -L::max() && L::epsilon() > 0;

#if CANN_ASC_STL_DETAIL_HAS_HALF()
static_assert(s::numeric_limits<half>::digits == 11);
#endif
#if CANN_ASC_STL_DETAIL_HAS_BFLOAT16()
static_assert(s::numeric_limits<bfloat16_t>::digits == 8);
#endif
#if CANN_ASC_STL_DETAIL_HAS_FP8_E4M3()
static_assert(!s::numeric_limits<float8_e4m3_t>::has_infinity);
#endif
#if CANN_ASC_STL_DETAIL_HAS_FP8_E5M2()
static_assert(s::numeric_limits<float8_e5m2_t>::has_infinity);
#endif
#if CANN_ASC_STL_DETAIL_HAS_FP8_E8M0()
static_assert(!s::numeric_limits<float8_e8m0_t>::is_signed);
#endif
#if CANN_ASC_STL_DETAIL_HAS_FLOAT128()
static_assert(s::numeric_limits<__float128>::digits == 113);
#endif
}

extern "C" __global__ __vector__ void example_limits_numeric_limits(__gm__ int* out)
{
    using F = s::numeric_limits<float>;
    using U = s::numeric_limits<unsigned char>;
    out[0] = F::min() > 0.0f && F::lowest() < 0.0f;
    out[1] = U::min();
    out[2] = U::max();
    out[3] = F::epsilon() > 0.0f && F::has_infinity;
    using I = s::numeric_limits<int>;
    using B = s::numeric_limits<bool>;
    using X = s::numeric_limits<sample>;
    static_assert(s::is_same_v<typename s::numeric_limits<const volatile int>::type, int>);
    out[4] = B::is_specialized && B::min() == false && B::max() == true && B::digits == 1;
    out[5] = I::is_integer && I::is_exact && I::is_signed && I::is_bounded;
    out[6] = U::is_modulo && !I::is_modulo;
    out[7] = X::is_specialized;
    out[8] = X::digits == 0 && X::max().member == 0;
    out[9] = F::radix;
    out[10] = F::digits;
    out[11] = F::digits10;
    out[12] = F::max_digits10;
    out[13] = F::min_exponent;
    out[14] = F::max_exponent;
    out[15] = F::min_exponent10;
    out[16] = F::max_exponent10;
    out[17] = F::round_error() == 0.5F && F::round_style == s::round_to_nearest;
    out[18] = F::has_denorm == s::denorm_present && s::bit_cast<unsigned>(F::denorm_min()) == 1U;
    out[19] = F::is_iec559 && !F::has_denorm_loss && !F::tinyness_before && !F::traps;
    out[20] = F::has_infinity && s::bit_cast<unsigned>(F::infinity()) == 0x7f800000U;
    const unsigned quiet = s::bit_cast<unsigned>(F::quiet_NaN());
    const unsigned signal = s::bit_cast<unsigned>(F::signaling_NaN());
    out[21] = F::has_quiet_NaN && (quiet & 0x7fc00000U) == 0x7fc00000U;
    out[22] = F::has_signaling_NaN && (signal & 0x7fc00000U) == 0x7f800000U &&
              (signal & 0x003fffffU) != 0;
    out[23] = s::numeric_limits<const int>::digits == 31 && s::numeric_limits<volatile int>::digits == 31;
    out[24] = double_bounds && D::digits == 53;
    out[25] = long_double_bounds && L::digits >= D::digits;
#if CANN_ASC_STL_DETAIL_HAS_HALF()
    out[26] = s::bit_cast<unsigned short>(s::numeric_limits<half>::max()) == 0x7bffU;
#else
    out[26] = s::bit_cast<unsigned>(F::max()) == 0x7f7fffffU;
#endif
}
```

## 关联API

- [本头文件的接口列表](asc_std_limits.md)
