# Header asc/std/limits

Provides the minimum, maximum, precision, and representation properties of numeric types

## Usage

```cpp
#include <asc/std/limits>
```

The [numeric_limits](numeric_limits.md) member table describes the type properties. Its examples use numeric bounds to initialize max pooling and saturate pixel values. See also [subnormal weights](float_denorm_style.md) and [rounding error checks](float_round_style.md).

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::float_denorm_style](float_denorm_style.md) | Enum | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::float_round_style](float_round_style.md) | Enum | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numeric_limits](numeric_limits.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
