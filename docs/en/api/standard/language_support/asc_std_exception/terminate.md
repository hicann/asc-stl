# asc::std::terminate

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

Header: `<asc/std/exception>`.

`asc::std::terminate` terminates the current execution and does not return. On the host it calls the installed termination handler. In a kernel it triggers a device fault.

Standard semantics reference: [cppreference `exception`](https://en.cppreference.com/w/cpp/header/exception).

## Function Prototype

```cpp
namespace asc::std {
[[noreturn]] void terminate() noexcept;
} // namespace asc::std
```

## Parameters

No parameters.

## Return Value

The return type is `void`. Once the function is entered, control never reaches the next statement in the caller.

## Constraints

- `[[noreturn]]` marks a call that never returns control to its caller. `noexcept` specifies that no C++ exception can propagate back to that caller.
- In AI Core SIMD and AI Core SIMT programming, terminates the current device execution. The specific status code of a device fault is not part of the interface guarantee.

## Example

### SIMT

Each descriptor contains an offset, length and four payload values. An invalid range calls terminate() before any payload read. Offset four with zero length represents a valid empty tile. Each thread processes one descriptor. (1,2,[10,20,30,40]), (4,0,[10,20,30,40]) and (0,4,[1,2,3,4]) yield [50,0,10].

```cpp
#include <asc/std/exception>
#include <asc/std/cstddef>

__global__ void sum_checked_tile(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const auto base = row * 6;
    const int begin = input[base];
    const int length = input[base + 1];
    if (begin < 0 || begin > 4 || length < 0 || length > 4 - begin) {
        asc::std::terminate();
    }
    int sum = 0;
    for (int j = 0; j < length; ++j) {
        sum += input[base + 2 + begin + j];
    }
    output[row] = sum;
}
```

### SIMD

Each descriptor contains an offset, length and four payload values. An invalid range calls terminate() before any payload read. Offset four with zero length represents a valid empty tile. Each core validates a row and broadcasts its slice sum to eight consumer shards. The three records above produce eight copies of 50, 0 and 10 respectively. Align the output to 32 bytes.

```cpp
#include <asc/std/exception>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_shards(__ubuf__ int* dest, int sum)
{
    unsigned lanes = 8;
    const vector_bool mask = asc_update_mask_b32(lanes);
    vector_int32_t values;
    asc_duplicate_scalar(values, sum, mask);
    asc_storealign(dest, values, mask);
}

__global__ __vector__ void publish_checked_tile(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const auto base = row * 6;
    const int begin = input[base];
    const int length = input[base + 1];
    if (begin < 0 || begin > 4 || length < 0 || length > 4 - begin) {
        asc::std::terminate();
    }
    int sum = 0;
    for (int j = 0; j < length; ++j) {
        sum += input[base + 2 + begin + j];
    }
    __ubuf__ int shards[8];
    fill_shards(shards, sum);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, shards, sizeof(shards));
    asc_sync();
}
```

### HOST

The Host packs a descriptor for a tile of capacity four. Widths 0, 2 and 4 become 0, 8 and 16 bytes. An upstream width of -1 or 5 invokes the current process’s installed terminate handler.

```cpp
#include <asc/std/exception>

long long prepare_host_tile(int width)
{
    static_assert(noexcept(asc::std::terminate()));
    if (width < 0 || width > 4) {
        asc::std::terminate();
    }
    return static_cast<long long>(width) * sizeof(int);
}
```

## Related APIs

- [API list for this header](asc_std_exception.md)
