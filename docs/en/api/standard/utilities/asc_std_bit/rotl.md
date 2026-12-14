# asc::std::rotl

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

`asc::std::rotl` rotates an unsigned value left by the int argument count. Negative counts rotate in the opposite direction.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr T rotl(const T value, const int count) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Unsigned integer type. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The unsigned integer value to be rotated left; the shifted-out high bits wrap around into the low bits. |
| `count` | Input | The number of bits to rotate left; it takes effect modulo the bit width of `T` and may be a value not less than the bit width. |

## Return Value

| Return type | Description |
| --- | --- |
| `T` | The rotated unsigned value. The effective count is taken modulo the bit width of T and shifted-out bits re-enter at the other end. |

## Constraints

Use `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, or `unsigned long long`. Targets with the 128-bit integer extension enabled also accept `__uint128_t`.

## Example

### SIMT programming: Shift a packed row across a periodic boundary

Each byte represents a periodic row of eight pixels, with bit k at column k. A thread adds the signed shift to each occupied column index, wrapping at the row boundary. For mask `0x81` and shift +1, column 7 wraps to column 0, giving `0x03`. Shifts −1 and 8 give `0xc0` and `0x81`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void shift_periodic_rows(const unsigned char* input, unsigned char* output, unsigned count, int shift)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = asc::std::rotl(input[i], shift);
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
