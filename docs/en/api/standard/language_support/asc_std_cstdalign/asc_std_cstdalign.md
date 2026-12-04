# Header asc/std/cstdalign

`__alignas_is_defined` is a C++17 compatibility macro. Use `alignas(16)` to request 16-byte alignment and `alignof(T)` to read the alignment of type `T` in bytes. These language features are available in both C++17 and C++20.

## Usage

```cpp
#include <asc/std/cstdalign>
```

In C++17 this header defines `__alignas_is_defined` as 1 unless it already has a definition. In C++20 the header leaves it as it was. See [__alignas_is_defined](alignas_is_defined.md) for the kernel output in each mode.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [__alignas_is_defined](alignas_is_defined.md) | Macro | C++17 only | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
