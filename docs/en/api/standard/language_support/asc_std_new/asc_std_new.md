# Header asc/std/new

Construct a single object or array in caller-supplied storage. The header also provides launder and types for selecting overloads.

## Usage

```cpp
#include <asc/std/new>
```

See [operator_new](operator_new.md) for a kernel call and its output. The first argument is a byte count. The second is a void* to storage with enough space and alignment for record. Calling the function returns that address. The placement new expression starts the object lifetime there. After ending the first lifetime, construct the second record in the same storage and use launder to read −4.

Both placement allocation functions belong to the global namespace. The Host uses the system <new>. SIMD supplies device implementations, and SIMT uses the runtime’s placement allocation support. The alignment and tag types, tag constants and launder belong to asc::std.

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
