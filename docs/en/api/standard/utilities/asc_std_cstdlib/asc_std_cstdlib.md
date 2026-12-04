# Header asc/std/cstdlib

This header provides integer quotient and remainder, absolute values, and a host-only aligned allocation function.

## Usage

```cpp
#include <asc/std/cstdlib>
```

The [div kernel](div.md) covers int, long, and long long and shows the result when this implementation substitutes 1 for a zero divisor.

This header exposes `abs` for `int`, `long`, `long long`, and supported floating-point types. See the [integer examples](labs.md), [floating-point examples](llabs.md), and [execution modes by overload](../../numerics/asc_std_cmath/abs.md). `aligned_alloc` is declared only during host compilation.

The header also imports [size_t](../../language_support/asc_std_cstddef/size_t.md) for byte counts and alignments.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::abs](abs.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::fabs](fabs.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::fabsf](fabs.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::fabsl](fabs.md) | Function | C++17+ | Host with long double enabled | Ascend 950 |
| [asc::std::aligned_alloc](aligned_alloc.md) | Function | `C++17+` | Host only | Ascend 950 |
| [asc::std::div](div.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::div_t](div_t.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::div_t::quot](div_t_quot.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::div_t::rem](div_t_rem.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::labs](labs.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ldiv](ldiv.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ldiv_t](ldiv_t.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ldiv_t::quot](ldiv_t_quot.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ldiv_t::rem](ldiv_t_rem.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::llabs](llabs.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::lldiv](lldiv.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::lldiv_t](lldiv_t.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::lldiv_t::quot](lldiv_t_quot.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::lldiv_t::rem](lldiv_t_rem.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
