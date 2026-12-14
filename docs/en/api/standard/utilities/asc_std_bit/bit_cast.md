# asc::std::bit_cast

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

Header: `<asc/std/bit>`.

`asc::std::bit_cast` copies the object representation and obtains a value of the target type when the size and trivially copyable constraints are satisfied.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class To, class From> [[nodiscard]] constexpr To bit_cast(const From& fx) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `To` | Target type of the bit conversion; must be trivially copyable and the same size as the source type. |
| `From` | Source type of the bit conversion; must be trivially copyable and the same size as the target type. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `fx` | Input | A `const From&` referring to the object whose bits are read as a value of type `To`. |

## Return Value

| Return type | Description |
| --- | --- |
| `To` | Returns a new value of the target type with the same object representation. |

## Constraints

- `To` and `From` must satisfy `sizeof(To) == sizeof(From)` and both must be trivially copyable types.
- When the compiler provides `__builtin_bit_cast`, the call can be used in constant expressions; otherwise it is implemented via a `memcpy` fallback, in which case `To` must be default constructible.
- The prototype's `constexpr` qualifier is conditional on that compiler capability. Without it, runtime calls remain available, including the floating-point codecs used by `<asc/std/cmath>` and `<asc/std/complex>`; do not use such calls in a `static_assert`.

## Example

### SIMT programming: Build radix-sort keys for floats

Each thread reads the bit pattern of one finite 32-bit float. It complements all bits of a negative value and flips the sign bit of other values. Sorting the resulting unsigned keys places negative numbers first and negative zero before positive zero. Inputs `[-2, -0, +0, 2]` produce keys `[0x3fffffff, 0x7fffffff, 0x80000000, 0xc0000000]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void float_sort_keys(const float* values, unsigned* keys, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned bits = asc::std::bit_cast<unsigned>(values[i]);
    const unsigned sign = 0x80000000u;
    keys[i] = (bits & sign) != 0 ? ~bits : bits ^ sign;
}
```

### SIMD programming: Fill a feature tile from its floating-point bit pattern

Launch one core per output tile of eight floats and use a 32-byte-aligned output buffer. The 32-bit kernel parameter encodes the IEEE 754 bit pattern of the fill value. The control code restores the float, then the vector function broadcasts it before the tile is copied to global memory. With `0x3f000000u`, every output element is 0.5.

```cpp
#include <asc/std/bit>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_eight(__ubuf__ float* tile, float value)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_float values;
    asc_duplicate_scalar(values, value, active);
    asc_storealign(tile, values, active);
}

__global__ __vector__ void fill_tile_value(__gm__ float* output, unsigned pattern)
{
    asc_init();
    __ubuf__ float tile[8];
    const float value = asc::std::bit_cast<float>(pattern);
    fill_eight(tile, value);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + block_idx * 8, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
