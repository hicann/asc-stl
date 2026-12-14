# Header asc/std/cwchar

Provides wide character types, conversion, and wide string operations.

## Usage

```cpp
#include <asc/std/cwchar>
```

[wcstok](wcstok.md) parses a thread-local copy of a tag and [wmemmove](wmemmove.md) handles overlap. Device [byte conversion](mbrtowc.md) follows fixed C-locale rules for valid bytes, null characters and invalid input.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::size_t](../../language_support/asc_std_cstddef/size_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::mbstate_t](../asc_std_cuchar/mbstate_t.md) | Type alias | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [NULL](null.md) | Macro | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [WCHAR_MAX](wchar_max.md) | Macro | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [WCHAR_MIN](wchar_min.md) | Macro | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [WEOF](weof.md) | Macro | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::btowc](btowc.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::mbrlen](mbrlen.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::mbrtowc](mbrtowc.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::mbsinit](mbsinit.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::mbsrtowcs](mbsrtowcs.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::wcrtomb](wcrtomb.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::wcscat](wcscat.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wcschr](wcschr.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wcscmp](wcscmp.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wcscoll](wcscoll.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::wcscpy](wcscpy.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wcscspn](wcscspn.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wcslen](wcslen.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wcsncat](wcsncat.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wcsncmp](wcsncmp.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wcsncpy](wcsncpy.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wcspbrk](wcspbrk.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wcsrchr](wcsrchr.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wcsrtombs](wcsrtombs.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::wcsspn](wcsspn.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wcsstr](wcsstr.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wcstok](wcstok.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::wcsxfrm](wcsxfrm.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::wctob](wctob.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::wint_t](wint_t.md) | Type alias | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::wmemchr](wmemchr.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wmemcmp](wmemcmp.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wmemcpy](wmemcpy.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wmemmove](wmemmove.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::wmemset](wmemset.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
