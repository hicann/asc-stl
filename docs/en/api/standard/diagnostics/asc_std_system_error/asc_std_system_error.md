# Header asc/std/system_error

Provides the lightweight errc enumeration and two class templates that identify types registered as error codes or error conditions.

## Usage

```cpp
#include <asc/std/system_error>
```

The [errc kernel example](errc.md) writes the success value and each of the three named errors. The two trait templates query type registration for error codes and error conditions.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::errc](errc.md) | Enum | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_error_code_enum](is_error_code_enum.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_error_condition_enum](is_error_condition_enum.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
