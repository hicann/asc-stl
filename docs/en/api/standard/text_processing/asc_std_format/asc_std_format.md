# Header asc/std/format

Provides type-safe format string parsing and formatting

## Usage

```cpp
#include <asc/std/format>
```

Use the end pointer from [format_to](format_to.md) to append characters. [format_to_n](format_to_n.md) bounds each record and [formatted_size](formatted_size.md) predicts its capacity. The [bounded result type](format_to_n_result.md) can be used independently in C++17. Typed formatting calls require C++20.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::basic_format_string](basic_format_string.md) | Class template | C++20+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::format_string](format_string.md) | Alias template | C++20+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::format_to](format_to.md) | Function template | C++20+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::format_to_n](format_to_n.md) | Function template | C++20+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::format_to_n_result](format_to_n_result.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::formatted_size](formatted_size.md) | Function template | C++20+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
