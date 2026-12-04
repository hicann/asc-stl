# Header asc/std/cerrno

Provides C-compatible errno error code macros

## Usage

```cpp
#include <asc/std/cerrno>
```

The Host exposes the platform’s mutable [errno](errno.md). Device kernels that need to report an error can explicitly write [EDOM](edom.md), [EILSEQ](eilseq.md) or [ERANGE](erange.md) to a caller-owned status slot.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [EDOM](edom.md) | Macro | C++17+ | Host (full interface), Device (constant interfaces) | Ascend 950 |
| [EILSEQ](eilseq.md) | Macro | C++17+ | Host (full interface), Device (constant interfaces) | Ascend 950 |
| [ERANGE](erange.md) | Macro | C++17+ | Host (full interface), Device (constant interfaces) | Ascend 950 |
| [errno](errno.md) | Macro | C++17+ | Host only, mutable errno state | Ascend 950 |
