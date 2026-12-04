# Header asc/std/limits

Provides the minimum, maximum, precision, and representation properties of numeric types

## Usage

```cpp
#include <asc/std/limits>
```

The [numeric_limits member table and kernel](numeric_limits.md) cover integral, floating-point, unspecialized and conditionally supported low-precision types. The enum pages below list all rounding and subnormal modes.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::float_denorm_style](float_denorm_style.md) | Enum | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::float_round_style](float_round_style.md) | Enum | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numeric_limits](numeric_limits.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
