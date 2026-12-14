# Header asc/std/barrier

Provides reusable synchronization barriers so that multiple threads continue execution after arriving at the same synchronization point

## Usage

```cpp
#include <asc/std/barrier>
```

[barrier](barrier.md) runs a completion function after two threads publish partial sums. [arrive](barrier_arrive.md) counts logical stripes, and [arrive_and_drop](barrier_arrive_and_drop.md) handles an input stream that ends early.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::barrier](barrier.md) | Class template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::barrier::arrival_token](barrier_arrival_token.md) | Class | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::barrier::arrive](barrier_arrive.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::barrier::arrive_and_drop](barrier_arrive_and_drop.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::barrier::arrive_and_wait](barrier_arrive_and_wait.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::barrier::barrier](barrier_barrier.md) | Constructor | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::barrier::max](barrier_max.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::barrier::wait](barrier_wait.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::barrier::operator=](barrier_operator_assign.md) | Deleted member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
