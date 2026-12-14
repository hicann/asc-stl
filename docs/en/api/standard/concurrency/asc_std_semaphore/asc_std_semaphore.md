# Header asc/std/semaphore

Provides counting-based synchronization that controls the number of concurrent accesses

## Usage

```cpp
#include <asc/std/semaphore>
```

[binary_semaphore](binary_semaphore.md) transfers a row mean between two threads. [release](counting_semaphore_release.md) publishes tile batches, and [try_acquire](counting_semaphore_try_acquire.md) handles a bias update that may be unavailable.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::binary_semaphore](binary_semaphore.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::counting_semaphore](counting_semaphore.md) | Class template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::counting_semaphore::counting_semaphore](counting_semaphore_counting_semaphore.md) | Constructor | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::counting_semaphore::acquire](counting_semaphore_acquire.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::counting_semaphore::max](counting_semaphore_max.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::counting_semaphore::release](counting_semaphore_release.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::counting_semaphore::try_acquire](counting_semaphore_try_acquire.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
