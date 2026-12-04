# 最小宽度整数类型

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

头文件为 `<asc/std/cstdint>`。

每一对类型至少提供所标示的位宽，包含一个有符号类型和一个无符号类型。least 类型在满足宽度要求的整数类型中选择存储空间最小的一种。

## 声明

这些是类型别名。直接使用带 asc::std:: 限定的名称声明变量或作为模板实参。

`asc::std::int_least8_t`, `asc::std::uint_least8_t`, `asc::std::int_least16_t`, `asc::std::uint_least16_t`, `asc::std::int_least32_t`, `asc::std::uint_least32_t`, `asc::std::int_least64_t`, `asc::std::uint_least64_t`

## 约束说明

后缀表示最低位宽。若需要精确的存储宽度，请选用对应的 intN_t 或 uintN_t。不同名称可能指向同一种底层整数类型。

## 调用示例

`out` 指向能容纳 8 个 `int` 的全局内存。按 8、16、32、64 位分组，每组先检查有符号类型，再检查无符号类型。每一项同时核对符号性及可表示位数；对有符号类型，将符号位加回 numeric_limits 的有效值位数。预期输出 `[1, 1, 1, 1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/cstdint>
#include <asc/std/limits>

namespace s = asc::std;
template <class T, int Width, bool Signed>
inline constexpr bool fits_width =
    s::numeric_limits<T>::is_integer && s::numeric_limits<T>::is_signed == Signed &&
    s::numeric_limits<T>::digits + (Signed ? 1 : 0) >= Width;

extern "C" __global__ __vector__ void example_cstdint_least_width_types(__gm__ int* out)
{
    out[0] = fits_width<s::int_least8_t, 8, true>;
    out[1] = fits_width<s::uint_least8_t, 8, false>;
    out[2] = fits_width<s::int_least16_t, 16, true>;
    out[3] = fits_width<s::uint_least16_t, 16, false>;
    out[4] = fits_width<s::int_least32_t, 32, true>;
    out[5] = fits_width<s::uint_least32_t, 32, false>;
    out[6] = fits_width<s::int_least64_t, 64, true>;
    out[7] = fits_width<s::uint_least64_t, 64, false>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
