# Header asc/std/cuchar

This header converts between multibyte characters and char16_t or char32_t code units. C++20 configurations with char8_t support also expose the char8_t conversions. The device subset handles single-byte ASCII.

## Usage

```cpp
#include <asc/std/cuchar>
```

See [c8rtomb](c8rtomb.md) for a kernel call and its output. The char8_t argument is one UTF-8 code unit. The char* points to a writable byte, and mbstate_t holds the conversion state. With the device’s fixed C locale, 0x7f is the last accepted value and writes one byte. The next value, 0x80, returns size_t(-1) and leaves the previous byte at 127. A null destination for ASCII A returns the length 1.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::size_t](../../language_support/asc_std_cstddef/size_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::c16rtomb](c16rtomb.md) | Function | C++17+ | Host (full interface), device side (C locale-related interfaces) | Ascend 950 |
| [asc::std::c32rtomb](c32rtomb.md) | Function | C++17+ | Host (full interface), device side (C locale-related interfaces) | Ascend 950 |
| [asc::std::c8rtomb](c8rtomb.md) | Function | C++20+ | Host (full interface), device side (C locale-related interfaces) | Ascend 950 |
| [asc::std::mbrtoc16](mbrtoc16.md) | Function | C++17+ | Host (full interface), device side (C locale-related interfaces) | Ascend 950 |
| [asc::std::mbrtoc32](mbrtoc32.md) | Function | C++17+ | Host (full interface), device side (C locale-related interfaces) | Ascend 950 |
| [asc::std::mbrtoc8](mbrtoc8.md) | Function | C++20+ | Host (full interface), device side (C locale-related interfaces) | Ascend 950 |
| [asc::std::mbstate_t](mbstate_t.md) | Type alias | C++17+ | Host (full interface), device side (C locale-related interfaces) | Ascend 950 |
