# asc::std::barrier::barrier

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

Header: `<asc/std/barrier>`.

`asc::std::barrier::barrier` initializes a `barrier` object with the constructor form listed on this page.

`completion` is the phase completion function object: in each phase (round), when all participating threads have arrived at the barrier and the arrival count is filled, it is invoked with no arguments by one of the threads; the invocation of the completion function must not throw. Omitting the second argument default-constructs the selected CompletionFunction. For barrier<>, the default type performs an empty operation.

This interface is available on the Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier).

## Function Prototype

```cpp
explicit barrier(long long expected, CompletionFunction completion = CompletionFunction());
barrier(const barrier&) = delete;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `expected` | Input | Initial arrival count of type long long, in the inclusive range from 0 to max(). An object initialized with zero can only be destroyed. A positive value gives the number of arrivals required in the first phase. |
| `completion` | Input | A function object passed by value. The thread that registers the last outstanding arrival invokes it once. |

## Return Value

No return value.

## Constraints

Construct the object before other threads access it. A barrier shared by SIMT threads requires GM storage with sufficient size and alignment for its type. Every thread that may run the callback must be able to access the objects it references. Keep a shared callback counter in GM as well.

The count and phase preconditions are specified in the [C++ draft barrier preconditions](https://eel.is/c++draft/thread.barrier.class).

With an explicit callback, the stored member is constructed from the by-value parameter as an rvalue. Passing `AddBias{output}` as the second argument stores the output address in the completion object. The stored callback is called without arguments, its return value is ignored, and it must not throw. The next phase starts after the callback returns. Copy construction is deleted and the class has no move constructor.

## Example

### SIMT programming: Configure a tile completion function

Thread 0 constructs a barrier with an initial count of two, stores the original value in `output[1]`, and arrives. Thread 1 writes the bias to `output[0]`. Its arrival triggers `AddBias`, which adds the original value to the bias. For input `[8, 3]`, the output `[11, 8]` holds the adjusted and original values.

Launch one one-dimensional block of 32 threads. Use separate input and output buffers of two integers each. Allocate separate global storage of at least `sizeof(asc::std::barrier<AddBias>)` bytes aligned to `alignof(asc::std::barrier<AddBias>)`. All threads participate in block synchronization. Only threads 0 and 1 arrive at the barrier.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

struct AddBias {
    int* output;

    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept
    {
        output[0] += output[1];
    }
};

__global__ void configure_tile_completion(const int* input, int* output, void* storage)
{
    using Gate = asc::std::barrier<AddBias>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(2, AddBias{output});
    }
    asc_syncthreads();

    auto* gate = static_cast<Gate*>(storage);
    if (lane == 0) {
        output[1] = input[0];
        gate->arrive();
    }
    asc_syncthreads();
    if (lane == 1) {
        output[0] = input[1];
        gate->arrive_and_wait();
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->~Gate();
    }
}
```

## Related APIs

- [API list for this header](asc_std_barrier.md)
