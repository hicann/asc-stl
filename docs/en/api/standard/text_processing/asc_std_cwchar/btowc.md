# asc::std::btowc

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

Header: `<asc/std/cwchar>`.

`asc::std::btowc` converts between a single-byte character and its wide character representation.

This interface is available on Host (full interface) and Device (C locale related interfaces).

Standard semantics reference: [cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar).

## Function Prototype

```cpp
namespace asc::std {
wint_t btowc(int value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The single-byte character value to convert to a wide character; it must be representable as unsigned char or equal to EOF, and when it equals EOF, WEOF is returned. |

## Return Value

| Return type | Description |
| --- | --- |
| `wint_t` | Returns the corresponding wide character; returns `WEOF` when the conversion is not possible. |

## Constraints

- The Host behavior follows the interface of the same name provided by the system `<cwchar>`; character conversion and collation are affected by the current C locale.
- Device is fixed to stateless single-byte conversion and supports only ASCII and the null character; out-of-range input reports failure as described in the return value of this interface.
- Different character sequences use independent state objects; string output buffers must have sufficient capacity.

## Example

### SIMT · Decode a single-byte tag

Input is an unsigned byte or the -1 end marker. Emit -1 for unconvertible bytes and end of input. Use a one-dimensional grid, one thread per record. `[-1,0,65,128]` gives `[-1,0,65,-1]`.

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void decode_field_byte(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto unit = asc::std::btowc(input[i]);
    output[i] = unit == WEOF ? -1 : static_cast<int>(unit);
}
```

## Related APIs

- [API list for this header](asc_std_cwchar.md)
