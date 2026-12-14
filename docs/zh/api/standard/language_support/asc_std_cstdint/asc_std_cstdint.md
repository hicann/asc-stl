# 头文件asc/std/cstdint

提供定宽整数、最小宽度整数、快速整数和相应的取值范围，以及构造整数字面常量的宏。

## 使用方式

```cpp
#include <asc/std/cstdint>
```

[int8_t](int8_t.md) 展示量化零点与块级激活限幅，[uint16_t](uint16_t.md) 展示 RGB565 像素打包与传感器字解码。[快速整数类型](fast_width_types.md) 用于临时累加，[最小宽度整数类型](least_width_types.md) 用于计数输出；需要固定张量布局时使用定宽类型。

整数别名按所需位宽选择。以 16 位为例，`int16_t` 恰好有 16 位，`int_least16_t` 是至少有 16 位的最小有符号整数类型，`int_fast16_t` 是系统为至少 16 位运算提供的快速类型。对应的无符号别名以 `uint` 开头。最宽的两个整数类型另见 [intmax_t](../../input_output/asc_std_cinttypes/intmax_t.md) 和 [uintmax_t](../../input_output/asc_std_cinttypes/uintmax_t.md)。

此头从平台 `<stdint.h>` 引入标准整数宏，并显式将 28 个整数类型别名引入 `asc::std`。本索引列出 C++17/20 的 61 个标准范围宏和常量构造宏。范围宏和常量宏在预处理阶段均直接按原名使用。

在 Ascend 950PR、CANN 9.2.2 的 SIMD 和 SIMT 编译配置中，下面三组有符号别名的实测大小如下，单位为字节。相同后缀不一定产生相同的存储布局。此配置的 `intptr_t` 和 `uintptr_t` 均为 8 字节。

| 类型族 | 后缀 8 | 后缀 16 | 后缀 32 | 后缀 64 |
| --- | --- | --- | --- | --- |
| `intN_t` | 1 | 2 | 4 | 8 |
| `int_leastN_t` | 1 | 2 | 4 | 8 |
| `int_fastN_t` | 1 | 8 | 8 | 8 |

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::intmax_t](../../input_output/asc_std_cinttypes/intmax_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uintmax_t](../../input_output/asc_std_cinttypes/uintmax_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [PTRDIFF_MAX](ptrdiff_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [PTRDIFF_MIN](ptrdiff_min.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [SIZE_MAX](size_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::int16_t](int16_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::int32_t](int32_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::int64_t](int64_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::int8_t](int8_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::intptr_t](intptr_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uint16_t](uint16_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uint32_t](uint32_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uint64_t](uint64_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uint8_t](uint8_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uintptr_t](uintptr_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::int_least8_t](least_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uint_least8_t](least_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::int_least16_t](least_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uint_least16_t](least_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::int_least32_t](least_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uint_least32_t](least_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::int_least64_t](least_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uint_least64_t](least_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::int_fast8_t](fast_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uint_fast8_t](fast_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::int_fast16_t](fast_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uint_fast16_t](fast_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::int_fast32_t](fast_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uint_fast32_t](fast_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::int_fast64_t](fast_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::uint_fast64_t](fast_width_types.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT8_MIN](exact_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT8_MAX](exact_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT8_MAX](exact_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT16_MIN](exact_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT16_MAX](exact_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT16_MAX](exact_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT32_MIN](exact_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT32_MAX](exact_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT32_MAX](exact_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT64_MIN](exact_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT64_MAX](exact_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT64_MAX](exact_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_LEAST8_MIN](least_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_LEAST8_MAX](least_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT_LEAST8_MAX](least_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_LEAST16_MIN](least_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_LEAST16_MAX](least_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT_LEAST16_MAX](least_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_LEAST32_MIN](least_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_LEAST32_MAX](least_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT_LEAST32_MAX](least_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_LEAST64_MIN](least_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_LEAST64_MAX](least_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT_LEAST64_MAX](least_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_FAST8_MIN](fast_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_FAST8_MAX](fast_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT_FAST8_MAX](fast_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_FAST16_MIN](fast_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_FAST16_MAX](fast_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT_FAST16_MAX](fast_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_FAST32_MIN](fast_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_FAST32_MAX](fast_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT_FAST32_MAX](fast_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_FAST64_MIN](fast_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_FAST64_MAX](fast_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT_FAST64_MAX](fast_width_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INTPTR_MIN](pointer_max_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INTPTR_MAX](pointer_max_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINTPTR_MAX](pointer_max_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INTMAX_MIN](pointer_max_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INTMAX_MAX](pointer_max_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINTMAX_MAX](pointer_max_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [SIG_ATOMIC_MIN](signal_wide_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [SIG_ATOMIC_MAX](signal_wide_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [WCHAR_MIN](signal_wide_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [WCHAR_MAX](signal_wide_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [WINT_MIN](signal_wide_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [WINT_MAX](signal_wide_limits.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT8_C](integer_constant_macros.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT8_C](integer_constant_macros.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT16_C](integer_constant_macros.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT16_C](integer_constant_macros.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT32_C](integer_constant_macros.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT32_C](integer_constant_macros.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT64_C](integer_constant_macros.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT64_C](integer_constant_macros.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INTMAX_C](integer_constant_macros.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINTMAX_C](integer_constant_macros.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
