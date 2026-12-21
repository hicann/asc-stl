# Header asc/std/cerrno

Provides C-compatible errno error code macros

## Usage

```cpp
#include <asc/std/cerrno>
```

The `errno` variable is available only on the host.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [EDOM](edom.md) | Macro | C++17+ | Host (full interface), Device (constant interfaces) | Ascend 950 |
| [EILSEQ](eilseq.md) | Macro | C++17+ | Host (full interface), Device (constant interfaces) | Ascend 950 |
| [ERANGE](erange.md) | Macro | C++17+ | Host (full interface), Device (constant interfaces) | Ascend 950 |
| [errno](errno.md) | Macro | C++17+ | Host only, mutable errno state | Ascend 950 |
