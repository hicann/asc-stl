# Header asc/std/source_location

Provides source location information such as the file name, function name, line, and column

## Usage

```cpp
#include <asc/std/source_location>
```

See [source_location](source_location.md) for a kernel call and its output. A default-constructed location has line zero. current takes two name pointers and two unsigned integers. Null pointers omit the names while 27 and 3 record the line and column. Copying the object preserves those coordinates.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::source_location](source_location.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::source_location::column](source_location_column.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::source_location::current](source_location_current.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::source_location::file_name](source_location_file_name.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::source_location::function_name](source_location_function_name.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::source_location::line](source_location_line.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::source_location::source_location](source_location_source_location.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::source_location::operator=](source_location_operator_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::source_location::~source_location](source_location_destructor_source_location.md) | Destructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
