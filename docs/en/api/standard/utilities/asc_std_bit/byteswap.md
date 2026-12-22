# asc::std::byteswap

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

`asc::std::byteswap` rearranges the object representation of an integer in reverse byte order.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class Integer, enable_if_t<__byteswap_allowed<remove_cv_t<Integer>>::value, int> = 0>
[[nodiscard]] constexpr Integer byteswap(Integer value) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Integer` | Integer type (signed or unsigned). |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The integer value to be rearranged in reverse byte order; only the byte order of the object representation is rearranged, and the bit values are unchanged. |

## Return Value

| Return type | Description |
| --- | --- |
| `Integer` | Returns the integer value after its bytes are reversed. |

## Constraints

This overload participates only when the cv-unqualified `Integer` is an integral type other than `bool`. Byte reversal is independent of native endianness. A one-byte value is unchanged.

## Example

### SIMT programming: Reverse the byte order of integer samples

One thread reverses the bytes of one integer sample in a data format conversion. Input and output have the same element type. For 16-bit unsigned samples, `[0x1234, 0x00ff]` becomes `[0x3412, 0xff00]`. The template also handles 32-bit, 64-bit and signed samples. Single-byte samples retain their values.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

template <class Word>
__global__ void reverse_sample_bytes(const Word* samples, Word* reversed, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    reversed[i] = asc::std::byteswap(samples[i]);
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
