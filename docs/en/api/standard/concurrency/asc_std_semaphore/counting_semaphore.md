# asc::std::counting_semaphore

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

Header: `<asc/std/semaphore>`.

`asc::std::counting_semaphore` coordinates threads acquiring and releasing resources through a permit count.

Standard semantics reference: [cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore).

## Declaration

```cpp
namespace asc::std {
template<ptrdiff_t least_max_value = INT_MAX>
class counting_semaphore {
public:
    static constexpr long long max() noexcept;
    explicit counting_semaphore(long long initial) noexcept;
    counting_semaphore(const counting_semaphore&) = delete;
    counting_semaphore& operator=(const counting_semaphore&) = delete;
    void release(long long update = 1) noexcept;
    bool try_acquire() noexcept;
    void acquire() noexcept;
};
} // namespace asc::std
```

These are the SIMT declarations. On the Host the constructor also defaults initial to zero. The nonnegative ptrdiff_t template argument least_max_value determines the long long returned by max(). The API provides untimed acquisition and a nonblocking try. It has no try_acquire_for or try_acquire_until members.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

The copy constructor and copy assignment operator are deleted. Threads access the same synchronization object through a pointer or reference.

The kernel checks both copy restrictions at compile time.

## Example

### SIMT programming: Distribute two ready tiles

Thread 0 sums the magnitudes in each of two tiles and releases two permits. Threads 1 and 2 acquire one permit each and copy their assigned sums. Inputs [-2,5,3,-1] give [7,4].

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::counting_semaphore<2>)` bytes aligned to `alignof(asc::std::counting_semaphore<2>)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void consume_tile_pairs(const int* input, int* output, int* partials, void* storage)
{
    using Slots = asc::std::counting_semaphore<2>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Slots(0);
    }
    asc_syncthreads();
    auto* slots = static_cast<Slots*>(storage);
    if (lane == 0) {
        for (unsigned i = 0; i < 2; ++i) {
            const int a = input[2 * i];
            const int b = input[2 * i + 1];
            partials[i] = (a < 0 ? -a : a) + (b < 0 ? -b : b);
        }
        slots->release(2);
    }
    asc_syncthreads();
    if (lane == 1 || lane == 2) {
        slots->acquire();
        output[lane - 1] = partials[lane - 1];
    }
    asc_syncthreads();
    if (lane == 0) {
        slots->~Slots();
    }
}
```

## Related APIs

- [API list for this header](asc_std_semaphore.md)
