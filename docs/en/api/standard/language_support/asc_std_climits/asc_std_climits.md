# Header asc/std/climits

Provides macros for the value ranges of the fundamental integer types

## Usage

```cpp
#include <asc/std/climits>
```

[UINT_MAX](uint_max.md) marks a missing match within a group. [UCHAR_MAX](uchar_max.md) shows tiled vector inversion of an alpha channel and per-pixel SIMT exposure clipping. [MB_LEN_MAX](mb_len_max.md) checks that an encoded character fits a fixed-capacity slot.

This header forwards the 19 integer and character limit macros specified for C++17/20 from the platform’s `<limits.h>`. MB_LEN_MAX counts bytes in a multibyte character. The remaining macros describe integer widths and bounds. Platform extensions depend on the toolchain.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [CHAR_BIT](char_bit.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CHAR_MAX](char_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [CHAR_MIN](char_min.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_MAX](int_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [INT_MIN](int_min.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LLONG_MAX](llong_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LLONG_MIN](llong_min.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LONG_MAX](long_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LONG_MIN](long_min.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [MB_LEN_MAX](mb_len_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [SCHAR_MAX](schar_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [SCHAR_MIN](schar_min.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [SHRT_MAX](shrt_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [SHRT_MIN](shrt_min.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UCHAR_MAX](uchar_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [UINT_MAX](uint_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [ULLONG_MAX](ullong_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [ULONG_MAX](ulong_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [USHRT_MAX](ushrt_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
