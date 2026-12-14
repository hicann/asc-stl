# asc::std::stable_partition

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

Header: `<asc/std/algorithm>`.

`asc::std::stable_partition` partitions the range according to a predicate while preserving the original order within each group; it executes sequentially within the execution entity where the caller resides.

Availability of this interface: Host; Host, AI Core SIMD programming.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template <class ForwardIterator, class Predicate>
constexpr ForwardIterator stable_partition(ForwardIterator first, ForwardIterator last, Predicate predicate);
}  // namespace asc::std
```

This prototype applies to `C++17+`; availability: Host, AI Core SIMD programming.

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `ForwardIterator` | Iterator type used to traverse the input range; must satisfy the traversal capability required by the prototype. |
| `Predicate` | Type of the callable object that determines whether an element satisfies the condition. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the input range. |
| `last` | Input | End position of the input range, exclusive. |
| `predicate` | Input | Callable object used to determine whether an element satisfies the condition. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `ForwardIterator` | Returns the boundary position between the two groups of elements after the stable partition. |

## Constraints

- Uses C++17.
- Non-allocating, non-recursive random-access pointer cores of stable_sort/stable_partition/inplace_merge.
- Host + ordinary AI Core.

## Example

### SIMD · Group active tags stably

Move positives ahead of zero entries, preserving order in each group.  Each vector core processes a record in its control section and writes an eight-word record via DMA. The first 4 words hold payload; trailing words are zero. Align output to 32 bytes and launch `count` cores. Input `[4,0,3,0]` gives `[4,3,0,0,0,0,0,0]`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void emit_stable_partition(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto tile = static_cast<asc::std::size_t>(block_idx);
    if (tile >= count) {
        return;
    }
    int values[4];
    for (unsigned j = 0; j < 4; ++j) {
        values[j] = input[4 * tile + j];
    }
    asc::std::stable_partition(values, values + 4, [](int x) { return x > 0; });
    __ubuf__ int record[8];
    for (unsigned j = 0; j < 8; ++j) {
        record[j] = j < 4 ? values[j] : 0;
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, record, sizeof(record));
    asc_sync();
}
```

## Related APIs

- [`asc::parallel::stable_partition`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_stable_partition.md): Submits an asynchronous device operation using an execution policy.
