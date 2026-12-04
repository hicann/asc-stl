# Header asc/std/barrier

Provides reusable synchronization barriers so that multiple threads continue execution after arriving at the same synchronization point

## Usage

```cpp
#include <asc/std/barrier>
```

See [barrier](barrier.md) for a kernel call and its output. Use a separate 256-byte GM allocation aligned for gate at storage. The completion callback increments the count at byte offset 128. An expected count of 2 requires two arrivals per phase. One arrive leaves one outstanding and the callback count at zero. Arrive_and_wait supplies the missing arrival. In the second phase arrive(2) supplies both. Each wait uses a token immediately after its phase completed.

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
