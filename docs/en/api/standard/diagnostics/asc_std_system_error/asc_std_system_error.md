# Header asc/std/system_error

Provides the lightweight errc enumeration and two class templates that identify types registered as error codes or error conditions.

## Usage

```cpp
#include <asc/std/system_error>
```

The [fixed-width field parser](errc.md) reports partial parses and overflow per element. The two trait examples [register a sampling code](is_error_code_enum.md) and [select records for retry](is_error_condition_enum.md).

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::errc](errc.md) | Enum | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_error_code_enum](is_error_code_enum.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_error_condition_enum](is_error_condition_enum.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
