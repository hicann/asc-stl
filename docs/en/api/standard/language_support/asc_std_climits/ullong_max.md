# ULLONG_MAX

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

Header: `<asc/std/climits>`.

`ULLONG_MAX` is the inclusive upper bound of the integer type `unsigned long long` on this target.

Standard semantics reference: [cppreference `climits`](https://en.cppreference.com/w/cpp/header/climits).

## Declaration

Use `ULLONG_MAX` without parentheses. On 950PR the expression has type `unsigned long long`.

## Constraints

Converting an integer to an unsigned type reduces it modulo the number of values that type can represent. Converting one past its maximum back to that type gives zero.

## Example

### SIMT programming: Count remaining sequence IDs

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. Compute how many higher 64-bit sequence IDs remain in each stream after the last assigned ID. Subtract the last ID from `ULLONG_MAX`, avoiding an increment that could wrap. `[0,ULLONG_MAX-2,ULLONG_MAX]` produces `[ULLONG_MAX,2,0]`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void remaining_sequence_ids(const unsigned long long* last_ids, unsigned long long* remaining, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    remaining[i] = ULLONG_MAX - last_ids[i];
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
