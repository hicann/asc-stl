# asc::std::mbrlen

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

`asc::std::mbrlen` processes wide characters or multibyte sequences under a multibyte conversion state saved by the caller.

This interface is available on Host (full interface) and Device (C locale related interfaces).

Standard semantics reference: [cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar).

## Function Prototype

```cpp
namespace asc::std {
size_t mbrlen(const char* input, size_t count, mbstate_t* state) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `input` | Input | The start of the multibyte sequence to decode, from which at most the number of bytes specified by the length parameter is read; the buffer is not required to be zero-terminated. A null pointer is handled according to the empty-string call rule of the corresponding function. |
| `count` | Input | The maximum number of input bytes that may be read; the input is not required to end with a null character. |
| `state` | Input/Output | The mbstate_t object that stores the multibyte conversion progress; it is updated according to the conversion result, and a null pointer uses the internal state. |

## Return Value

| Return type | Description |
| --- | --- |
| `size_t` | Returns the number of input bytes consumed by the completed character; returns 0 for the null character, size_t(-1) for an encoding error, and size_t(-2) for insufficient input. |

## Constraints

- The Host behavior follows the interface of the same name provided by the system `<cwchar>`; character conversion and collation are affected by the current C locale.
- Device is fixed to stateless single-byte conversion and supports only ASCII and the null character; out-of-range input reports failure as described in the return value of this interface.
- Different character sequences use independent state objects; string output buffers must have sufficient capacity.

## Example

### SIMT · Inspect the first readable byte of a token

Each row holds a byte value and its readable length (0 or 1). Output bytes consumed, encoding invalid input and insufficient input as -1 and -2. Use a one-dimensional grid, one thread per record. `[65,1,0,1,128,1,65,0]` gives `[1,0,-1,-2]`.

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void inspect_token_width(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char first = static_cast<char>(input[2 * i]);
    const unsigned length = static_cast<unsigned>(input[2 * i + 1]);
    const auto used = asc::std::mbrlen(&first, length, nullptr);
    if (used == static_cast<asc::std::size_t>(-1)) {
        output[i] = -1;
    } else if (used == static_cast<asc::std::size_t>(-2)) {
        output[i] = -2;
    } else {
        output[i] = static_cast<int>(used);
    }
}
```

## Related APIs

- [API list for this header](asc_std_cwchar.md)
