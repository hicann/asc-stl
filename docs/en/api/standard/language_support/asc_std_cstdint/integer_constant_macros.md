# Integer constant macros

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

Include `<asc/std/cstdint>`.

`INTN_C` and `UINTN_C` (where N is 8, 16, 32, or 64) form an integer constant expression whose type matches the promoted least-width integer type. INTMAX_C and UINTMAX_C use the maximum-width types. A narrow unsigned type can promote to int.

## Declaration

Each function-like macro takes an unsuffixed integer literal representable in the corresponding type, for example INT16_C(0x1234).

`INT8_C`, `UINT8_C`, `INT16_C`, `UINT16_C`, `INT32_C`, `UINT32_C`, `INT64_C`, `UINT64_C`, `INTMAX_C`, `UINTMAX_C`

## Constraints

Pass a single unsuffixed integer literal. For a negative value put unary minus outside the invocation, for example `-INT32_C(7)`.

## Example

### SIMT programming: Extract a 48-bit sample clock

Use a one-dimensional grid covering `count` tasks, with one task per active thread. A record stores its device ID in the high 16 bits and a clock tick in the low 48. Use `UINT64_C` to construct a mask that retains all 48 bits under the target integer model. `0xABCD123456789ABC` produces `0x123456789ABC`. The width in the macro name refers to a least-width integer type, subject to integer promotion.

```cpp
#include <asc/std/cstdint>

__global__ void unpack_sample_clock(const asc::std::uint64_t* records, asc::std::uint64_t* clock_ticks, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr auto clock_mask = UINT64_C(0x0000ffffffffffff);
    clock_ticks[i] = records[i] & clock_mask;
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
