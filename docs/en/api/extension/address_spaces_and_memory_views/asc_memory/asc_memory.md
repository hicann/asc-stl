# Header asc/memory

[Browse declarations, parameters and examples by API name](api_reference.md)

Provides non-owning GM and UB memory views, memory space property queries, and alignment helpers

For AIV tensor conversion, see [Tensor views and indexed UB access](device/indexed.md).

## Usage

```cpp
#include <asc/memory>
```

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::aligned_size](aligned_size.md) | Function template | C++17+ | See individual members or overloads | Ascend 950 |
| [asc::arena_allocator](arena_allocator.md) | Class template | C++17+ | See individual members or overloads | Ascend 950 |
| [asc::gm_span](gm_span.md) | Class template | C++17+ | See individual members or overloads | Ascend 950 |
| [asc::is_aligned](is_aligned.md) | Function template | C++17+ | See individual members or overloads | Ascend 950 |
| [asc::memory_space](memory_space.md) | Enum | C++17+ | See individual members or overloads | Ascend 950 |
| [asc::memory_space_of](memory_space_of.md) | Class template | C++17+ | See individual members or overloads | Ascend 950 |
| [asc::memory_space_of_v](memory_space_of_v.md) | Variable template | C++17+ | See individual members or overloads | Ascend 950 |
| [asc::monotonic_arena](monotonic_arena.md) | Class | C++17+ | See individual members or overloads | Ascend 950 |
| [asc::pointer_attributes](pointer_attributes.md) | Class | C++17+ | See individual members or overloads | Ascend 950 |
| [asc::temporary_storage_ref](temporary_storage_ref.md) | Class | C++17+ | See individual members or overloads | Ascend 950 |
| [asc::ub_span](ub_span.md) | Class template | C++17+ | See individual members or overloads | Ascend 950 |
