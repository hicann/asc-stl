# Header asc/std/new

Construct a single object or array in caller-supplied storage. The header also provides launder and types for selecting overloads.

## Usage

```cpp
#include <asc/std/new>
```

[Placement new](operator_new.md) and [placement new[]](operator_new_array.md) construct tile records and elements in caller-provided local storage. [launder](launder.md) recovers the replacement record, and [nothrow](nothrow.md) selects a fallible channel lookup.

In the SIMD examples each vector core loads up to eight pairs of tile metadata into UB and writes the valid results in one transfer after the object or tag operation. In the SIMT examples each thread handles one tile.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::launder](launder.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [::operator new](operator_new.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [::operator new\[\]](operator_new_array.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::align_val_t](align_val_t.md) | Enum | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::destroying_delete_t](destroying_delete_t.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::destroying_delete](destroying_delete.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::nothrow](nothrow.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::nothrow_t](nothrow_t.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
