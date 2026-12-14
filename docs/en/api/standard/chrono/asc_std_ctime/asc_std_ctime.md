# Header asc/std/ctime

Provides C-compatible date and time types and functions

## Usage

```cpp
#include <asc/std/ctime>
```

[clock](clock.md) samples local device ticks. [difftime](difftime.md) subtracts supplied timestamps in seconds. Capture a calendar timestamp on the host with [timespec_get](timespec_get.md).

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [CLOCKS_PER_SEC](clocks_per_sec.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::clock](clock.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::clock_t](clock_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::difftime](difftime.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::time](time.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::time_t](time_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::timespec](timespec.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::timespec_get](timespec_get.md) | Function | `C++17+` | Host | Ascend 950 |
| [TIME_UTC](time_utc.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::size_t](size_t.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::timespec::tv_sec](timespec.md) | Data member | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::timespec::tv_nsec](timespec.md) | Data member | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
