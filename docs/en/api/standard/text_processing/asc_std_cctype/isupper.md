# asc::std::isupper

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

Header: `<asc/std/cctype>`.

`asc::std::isupper` determines whether the input is an uppercase letter; it returns nonzero for a match and zero otherwise.

Standard semantics reference: [cppreference `cctype`](https://en.cppreference.com/w/cpp/header/cctype).

## Function Prototype

```cpp
namespace asc::std {
int isupper(int value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | An `int` holding an unsigned byte value or the end-of-input marker `EOF`. |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | On device, returns nonzero for A–Z and zero otherwise, including for EOF. |

## Constraints

Pass an int holding EOF or a value representable as unsigned char. Convert a possibly signed char to unsigned char before promotion to int. Preserve EOF when it comes from an input function. Device code uses fixed C-locale rules. Host code delegates to its standard library.

## Example

### SIMT programming · validate uppercase operator tags

Operator tags must consist of three uppercase ASCII letters. Each thread validates one tag and writes an acceptance flag. Cover `count` items with a one-dimensional grid. The input has `3 × count` bytes. Use a separate output of `count` bytes.

```cpp
#include <asc/std/cctype>
#include <asc/std/cstddef>

__global__ void validate_op_tags(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned char* tag = input + 3 * i;
    output[i] = asc::std::isupper(tag[0]) && asc::std::isupper(tag[1]) && asc::std::isupper(tag[2]);
}
```

`"ADD"`, `"aDD"`, `"R2D"` → `[1, 0, 0]`.

## Related APIs

- [API list for this header](asc_std_cctype.md)
