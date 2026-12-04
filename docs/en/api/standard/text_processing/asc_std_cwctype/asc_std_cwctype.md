# Header asc/std/cwctype

Provides wide character classification, case tests, and case conversion.

## Usage

```cpp
#include <asc/std/cwctype>
```

Use [wint_t](wint_t.md) to hold wide characters and [WEOF](weof.md). The [iswalnum](iswalnum.md) example distinguishes digits, English letters, and end of input on device. Look up a classification with [wctype](wctype.md) and a case mapping with [wctrans](wctrans.md).

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [WEOF](weof.md) | Macro | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::wint_t](wint_t.md) | Type alias | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::iswalnum](iswalnum.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::iswalpha](iswalpha.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::iswblank](iswblank.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::iswcntrl](iswcntrl.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::iswctype](iswctype.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::iswdigit](iswdigit.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::iswgraph](iswgraph.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::iswlower](iswlower.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::iswprint](iswprint.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::iswpunct](iswpunct.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::iswspace](iswspace.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::iswupper](iswupper.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::iswxdigit](iswxdigit.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::towctrans](towctrans.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::towlower](towlower.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::towupper](towupper.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::wctrans](wctrans.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::wctrans_t](wctrans_t.md) | Type alias | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::wctype](wctype.md) | Function | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
| [asc::std::wctype_t](wctype_t.md) | Type alias | C++17+ | Host (full interface), Device (C locale related interfaces) | Ascend 950 |
