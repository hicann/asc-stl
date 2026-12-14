# asc::std::latch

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

Header: `<asc/std/latch>`.

`asc::std::latch` coordinates thread waiting on a one-shot completion condition through a decrementing count.

Standard semantics reference: [cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch).

## Declaration

```cpp
namespace asc::std {
class latch {
public:
    static constexpr ptrdiff_t max() noexcept;
    explicit constexpr latch(ptrdiff_t expected) noexcept;
    latch(const latch&) = delete;
    latch& operator=(const latch&) = delete;
    void count_down(ptrdiff_t update = 1) noexcept;
    bool try_wait() const noexcept;
    void wait() const noexcept;
    void arrive_and_wait(ptrdiff_t update = 1) noexcept;
};
} // namespace asc::std
```

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

The copy constructor and copy assignment operator are deleted. Threads access the same synchronization object through a pointer or reference.

The kernel checks both copy restrictions at compile time.

## Example

### SIMT programming: Combine two partial row sums

Threads 0 and 1 each sum two adjacent inputs, store the two partials separately and report their arrivals. Thread 0 combines them once both are ready. Row `[2,5,7,3]` gives 17.

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::latch)` bytes aligned to `alignof(asc::std::latch)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/latch>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void sum_row_halves(const int* input, int* output, int* partials, void* storage)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) asc::std::latch(2);
    }
    asc_syncthreads();
    auto* gate = static_cast<asc::std::latch*>(storage);
    if (lane < 2) {
        partials[lane] = input[2 * lane] + input[2 * lane + 1];
        gate->count_down();
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->wait();
        output[0] = partials[0] + partials[1];
        gate->~latch();
    }
}
```

## Related APIs

- [API list for this header](asc_std_latch.md)
