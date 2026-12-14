# Header asc/std/charconv

Provides locale-independent conversions between character sequences and numeric values

## Usage

```cpp
#include <asc/std/charconv>
```

The public header converts between integer values and character ranges. `chars_format` represents format options. Floating-point text conversion is currently unavailable.

[Parsing quantization records and gathering tiles](from_chars_function_template.md) covers SIMT per-row parsing and SIMD control-side tile selection. [Formatting fixed-width fields](to_chars_function_template.md) shows decimal and hexadecimal output.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::chars_format](chars_format.md) | Enum | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::errc](errc.md) | Enum | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::from_chars (function)](from_chars_function.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::from_chars (function template)](from_chars_function_template.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::from_chars_result](from_chars_result.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::from_chars_result::operator bool](from_chars_result_operator_bool.md) | Conversion function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::to_chars (function)](to_chars_function.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::to_chars (function template)](to_chars_function_template.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::to_chars_result](to_chars_result.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::to_chars_result::operator bool](to_chars_result_operator_bool.md) | Conversion function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::to_chars_result::`operator!=`](to_chars_result_operator_not_equal.md) | Non-member friend function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::to_chars_result::`operator==`](to_chars_result_operator_equal.md) | Non-member friend function | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
