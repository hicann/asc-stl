# Header asc/std/cinttypes

Provides maximum-width integer types and arithmetic, plus the two decimal output format fragments PRIdMAX and PRIuMAX.

## Usage

```cpp
#include <asc/std/cinttypes>
```

Use [imaxdiv](imaxdiv.md) to obtain both results and [imaxdiv_t](imaxdiv_t.md) for their field definitions. This header supplies [PRIdMAX](pridmax.md) and [PRIuMAX](priumax.md) only when each name is still undefined. Any other `PRI` output macros or `SCN` input macros must come from another header.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [PRIdMAX](pridmax.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [PRIuMAX](priumax.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::imaxabs](imaxabs.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::imaxdiv](imaxdiv.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::imaxdiv_t](imaxdiv_t.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::intmax_t](intmax_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::uintmax_t](uintmax_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
