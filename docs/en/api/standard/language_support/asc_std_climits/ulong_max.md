# ULONG_MAX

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

`ULONG_MAX` is the inclusive upper bound of the integer type `unsigned long` on this target.

Standard semantics reference: [cppreference `climits`](https://en.cppreference.com/w/cpp/header/climits).

## Declaration

Use `ULONG_MAX` without parentheses. On 950PR the expression has type `unsigned long`.

## Constraints

Converting an integer to an unsigned type reduces it modulo the number of values that type can represent. Converting one past its maximum back to that type gives zero.

## Example

### SIMT programming: Compute per-shard allocation sizes

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. Each tile occupies 32 bytes. Compute the allocation size for each shard, checking `ULONG_MAX / 32` before multiplication. `ULONG_MAX` marks overflow and cannot be a valid multiple of 32. For `[0,2,ULONG_MAX/32,ULONG_MAX/32+1]`, the second result is 64 and the last is the error marker.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void checked_tile_bytes(const unsigned long* tile_counts, unsigned long* bytes, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto tiles = tile_counts[i];
    bytes[i] = tiles > ULONG_MAX / 32 ? ULONG_MAX : tiles * 32;
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
