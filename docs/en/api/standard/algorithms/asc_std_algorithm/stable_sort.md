# asc::std::stable_sort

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

`asc::std::stable_sort` sorts the range while preserving the original relative order of equivalent elements; it executes sequentially within the execution entity where the caller resides.

Availability of this interface: Host, AI Core SIMD programming.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template <class RandomAccessIterator, class Compare>
constexpr void stable_sort(RandomAccessIterator first, RandomAccessIterator last, Compare compare);
}  // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template <class RandomAccessIterator>
constexpr void stable_sort(RandomAccessIterator first, RandomAccessIterator last);
}  // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `RandomAccessIterator` | Iterator type used to traverse the input range; must satisfy the traversal capability required by the prototype. |
| `Compare` | Type of the comparison object that defines the order of elements. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the input range. |
| `last` | Input | End position of the input range, exclusive. |
| `compare` | Input | Comparison object used to determine the order of elements. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `RandomAccessIterator` | Iterator type used to traverse the input range; must satisfy the traversal capability required by the prototype. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the input range. |
| `last` | Input | End position of the input range, exclusive. |

## Return Value

No return value.

## Constraints

- The endpoints must belong to the same sequence. Library assertions check `last - first >= 0` and permit empty ranges.
- Non-allocating, non-recursive random-access pointer cores of stable_sort/stable_partition/inplace_merge.
- Host + ordinary AI Core.

## Example

### SIMD · Stably sort jobs by priority

Input offsets identify channels. Return channel indices ordered by priority, preserving input order on ties.  Each vector core processes a record in its control section and writes an eight-word record via DMA. The first 4 words hold payload; trailing words are zero. Align output to 32 bytes and launch `count` cores. Input `[2,1,2,1]` gives `[1,3,0,2,0,0,0,0]`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void emit_stable_sort(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto tile = static_cast<asc::std::size_t>(block_idx);
    if (tile >= count) {
        return;
    }
    struct Job { int priority; int channel; };
    Job jobs[4];
    for (int j = 0; j < 4; ++j) {
        jobs[j] = {input[4 * tile + j], j};
    }
    asc::std::stable_sort(jobs, jobs + 4, [](const Job& a, const Job& b) { return a.priority < b.priority; });
    __ubuf__ int record[8];
    for (unsigned j = 0; j < 8; ++j) {
        record[j] = j < 4 ? jobs[j].channel : 0;
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, record, sizeof(record));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_algorithm.md)
