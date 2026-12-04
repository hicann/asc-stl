# Header asc/std/latch

Provides one-shot countdown synchronization; after the count is decremented to zero, waiting threads can continue execution

## Usage

```cpp
#include <asc/std/latch>
```

A latch counts down once. The single-thread SIMT kernel in [latch](latch.md) starts at 2. Its first arrival leaves try_wait() false and its last arrival makes try_wait() true. To share the latch, construct it in global memory before other threads use it.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::latch](latch.md) | Class | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::latch::arrive_and_wait](latch_arrive_and_wait.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::latch::count_down](latch_count_down.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::latch::latch](latch_latch.md) | Constructor | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::latch::max](latch_max.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::latch::try_wait](latch_try_wait.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::latch::wait](latch_wait.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
