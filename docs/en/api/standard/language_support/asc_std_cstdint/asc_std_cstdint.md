# Header asc/std/cstdint

Provides exact-width, least-width, and fast integer types, their limits, and macros for forming integer constants.

## Usage

```cpp
#include <asc/std/cstdint>
```

[int8_t](int8_t.md) demonstrates quantization zero-point correction and tile-wise activation clipping. [uint16_t](uint16_t.md) covers RGB565 packing and sensor-word decoding. [Fast integer types](fast_width_types.md) serve as local accumulators and [least-width integer types](least_width_types.md) as count outputs. Exact-width types define fixed tensor layouts.

Choose the integer type by its width requirement. For example, `int16_t` has exactly 16 bits, `int_least16_t` is the smallest signed integer type with at least 16 bits, and `int_fast16_t` is the platform’s fast signed type with at least 16 bits. Their unsigned counterparts begin with `uint`. For the widest integer types, see [intmax_t](../../input_output/asc_std_cinttypes/intmax_t.md) and [uintmax_t](../../input_output/asc_std_cinttypes/uintmax_t.md).

This header forwards the standard integer macros from the platform’s `<stdint.h>` and explicitly exposes 28 integer aliases in `asc::std`. The index lists the 61 standard limit and constant macros for C++17/20. Use their unqualified macro names.

The table gives the measured sizes in bytes for these signed type families in both SIMD and SIMT builds on Ascend 950PR with CANN 9.2.2. Aliases with the same suffix can have different storage layouts. Both `intptr_t` and `uintptr_t` occupy eight bytes on this configuration.

| Type family | Suffix 8 | Suffix 16 | Suffix 32 | Suffix 64 |
| --- | --- | --- | --- | --- |
| `intN_t` | 1 | 2 | 4 | 8 |
| `int_leastN_t` | 1 | 2 | 4 | 8 |
| `int_fastN_t` | 1 | 8 | 8 | 8 |

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::intmax_t](../../input_output/asc_std_cinttypes/intmax_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uintmax_t](../../input_output/asc_std_cinttypes/uintmax_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [PTRDIFF_MAX](ptrdiff_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [PTRDIFF_MIN](ptrdiff_min.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [SIZE_MAX](size_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::int16_t](int16_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::int32_t](int32_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::int64_t](int64_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::int8_t](int8_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::intptr_t](intptr_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uint16_t](uint16_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uint32_t](uint32_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uint64_t](uint64_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uint8_t](uint8_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uintptr_t](uintptr_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::int_least8_t](least_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uint_least8_t](least_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::int_least16_t](least_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uint_least16_t](least_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::int_least32_t](least_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uint_least32_t](least_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::int_least64_t](least_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uint_least64_t](least_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::int_fast8_t](fast_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uint_fast8_t](fast_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::int_fast16_t](fast_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uint_fast16_t](fast_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::int_fast32_t](fast_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uint_fast32_t](fast_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::int_fast64_t](fast_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uint_fast64_t](fast_width_types.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT8_MIN](exact_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT8_MAX](exact_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT8_MAX](exact_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT16_MIN](exact_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT16_MAX](exact_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT16_MAX](exact_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT32_MIN](exact_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT32_MAX](exact_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT32_MAX](exact_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT64_MIN](exact_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT64_MAX](exact_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT64_MAX](exact_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_LEAST8_MIN](least_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_LEAST8_MAX](least_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT_LEAST8_MAX](least_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_LEAST16_MIN](least_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_LEAST16_MAX](least_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT_LEAST16_MAX](least_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_LEAST32_MIN](least_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_LEAST32_MAX](least_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT_LEAST32_MAX](least_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_LEAST64_MIN](least_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_LEAST64_MAX](least_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT_LEAST64_MAX](least_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_FAST8_MIN](fast_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_FAST8_MAX](fast_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT_FAST8_MAX](fast_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_FAST16_MIN](fast_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_FAST16_MAX](fast_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT_FAST16_MAX](fast_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_FAST32_MIN](fast_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_FAST32_MAX](fast_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT_FAST32_MAX](fast_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_FAST64_MIN](fast_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_FAST64_MAX](fast_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT_FAST64_MAX](fast_width_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INTPTR_MIN](pointer_max_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INTPTR_MAX](pointer_max_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINTPTR_MAX](pointer_max_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INTMAX_MIN](pointer_max_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INTMAX_MAX](pointer_max_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINTMAX_MAX](pointer_max_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [SIG_ATOMIC_MIN](signal_wide_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [SIG_ATOMIC_MAX](signal_wide_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [WCHAR_MIN](signal_wide_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [WCHAR_MAX](signal_wide_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [WINT_MIN](signal_wide_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [WINT_MAX](signal_wide_limits.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT8_C](integer_constant_macros.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT8_C](integer_constant_macros.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT16_C](integer_constant_macros.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT16_C](integer_constant_macros.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT32_C](integer_constant_macros.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT32_C](integer_constant_macros.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT64_C](integer_constant_macros.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT64_C](integer_constant_macros.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INTMAX_C](integer_constant_macros.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINTMAX_C](integer_constant_macros.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
