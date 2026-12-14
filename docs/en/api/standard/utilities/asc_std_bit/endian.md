# asc::std::endian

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

`asc::std::endian` lists the big-endian, little-endian, and native byte order labels.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Declaration

```cpp
namespace asc::std {
enum class endian;
} // namespace asc::std
```


| Enumerator | Meaning |
| --- | --- |
| `little` | The least significant byte has the lowest address. |
| `big` | The most significant byte has the lowest address. |
| `native` | The order of the current compilation target. |

## Constraints

- `endian::native` equals either `endian::little` or `endian::big`; mixed byte orders are not supported.
- The value of native is selected at compile time. A 950PR kernel is little-endian. Portable code can compare the enumerators to determine the order on its target.

## Example

### SIMT programming: Decode big-endian samples

The aligned input buffer holds 16-bit words whose bytes were copied unchanged from a big-endian file. One thread decodes one sample. A little-endian target swaps the bytes; a big-endian target keeps the value. The bytes `[0x12, 0x34, 0x00, 0xff]` decode to values `[4660, 255]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void decode_big_endian_samples(const unsigned short* words, unsigned short* samples, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned short stored = words[i];
    if constexpr (asc::std::endian::native == asc::std::endian::little) {
        samples[i] = asc::std::byteswap(stored);
    } else {
        samples[i] = stored;
    }
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
