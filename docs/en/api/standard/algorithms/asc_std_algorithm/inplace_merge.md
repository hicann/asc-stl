# asc::std::inplace_merge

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

`asc::std::inplace_merge` merges two adjacent sorted subranges in place within the original range; it executes sequentially within the execution entity of the caller.

This interface is available in Host and AI Core SIMD programming.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template <class BidirectionalIterator, class Compare>
constexpr void inplace_merge(
    BidirectionalIterator first, BidirectionalIterator middle, BidirectionalIterator last, Compare compare);
}  // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template <class BidirectionalIterator>
constexpr void inplace_merge(BidirectionalIterator first, BidirectionalIterator middle, BidirectionalIterator last);
}  // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `BidirectionalIterator` | Iterator type used to traverse the input range; must satisfy the traversal capability required by the prototype. |
| `Compare` | Comparison object type that defines the ordering of the elements. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the input range. |
| `middle` | Input | Iterator pointing to the position of this operation; the range it points to must remain valid during the call. |
| `last` | Input | End position of the input range, not included. |
| `compare` | Input | Comparison object used to determine the ordering of the elements. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `BidirectionalIterator` | Iterator type used to traverse the input range; must satisfy the traversal capability required by the prototype. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the input range. |
| `middle` | Input | Iterator pointing to the position of this operation; the range it points to must remain valid during the call. |
| `last` | Input | End position of the input range, not included. |

## Return Value

No return value.

## Constraints

- The non-allocating, non-recursive random-access pointer core of stable_sort/stable_partition/inplace_merge.
- Host plus ordinary AI Core.

## Example

### SIMD · Merge two sorted runs in place

Stage two sorted triplets and merge them within that storage.  Each vector core processes a record in its control section and writes an eight-word record via DMA. The first 6 words hold payload; trailing words are zero. Align output to 32 bytes and launch `count` cores. Input `[1,3,4,2,3,5]` gives `[1,2,3,3,4,5,0,0]`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void emit_inplace_merge(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto tile = static_cast<asc::std::size_t>(block_idx);
    if (tile >= count) {
        return;
    }
    int values[6];
    for (unsigned j = 0; j < 6; ++j) {
        values[j] = input[6 * tile + j];
    }
    asc::std::inplace_merge(values, values + 3, values + 6);
    __ubuf__ int record[8];
    for (unsigned j = 0; j < 8; ++j) {
        record[j] = j < 6 ? values[j] : 0;
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, record, sizeof(record));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_algorithm.md)
