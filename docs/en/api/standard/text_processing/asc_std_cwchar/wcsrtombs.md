# asc::std::wcsrtombs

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

`asc::std::wcsrtombs` converts a wide string to a multibyte string.

This interface is available on Host (full interface) and Device (C locale related interfaces).

Standard semantics reference: [cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar).

## Function Prototype

```cpp
namespace asc::std {
size_t wcsrtombs(char* destination, const wchar_t** source, size_t count, mbstate_t* state) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `destination` | Output | The destination storage that receives the result. This call executes synchronously and the writes are complete when it returns; the destination storage only needs to remain valid for the duration of the call, and sufficient space must be reserved for the content to be written. |
| `source` | Input/Output | The pointer to the current input cursor; when the null character conversion completes, the cursor is set to null, otherwise it is updated to the next unconverted position. A length query with a null destination does not modify the cursor; the source sequence must remain valid for the duration of the call. |
| `count` | Input | When destination is non-null, the maximum number of bytes to write; when it is null, the full output length is computed. |
| `state` | Input/Output | Host uses the supplied `mbstate_t` object for conversion state or an internal state if the pointer is null. Device ignores this parameter and neither reads nor modifies the state object. |

## Return Value

| Return type | Description |
| --- | --- |
| `size_t` | Returns the number of bytes of the multibyte sequence produced, excluding the terminating null character; returns size_t(-1) for an encoding error. When destination is null, the required number of bytes is computed. |

## Constraints

- The source pointer and the string it points to must be valid. The destination may be null for a length query.
- The Host behavior follows the interface of the same name provided by the system `<cwchar>`; character conversion and collation are affected by the current C locale.
- Device is fixed to stateless single-byte conversion and supports only ASCII and the null character; out-of-range input reports failure as described in the return value of this interface.
- On Host, use separate state objects when converting multiple sequences concurrently.
- On Device, resume a partial conversion from the updated `*source`.

## Example

### SIMT · Size a wide tag before export

Append a terminator to at most two code units. Query the byte count with a null destination, writing -1 for invalid wide input. Use a one-dimensional grid, one thread per record. `[65,0,65,66,65,9733]` gives `[1,2,-1]`.

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void size_wide_export(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const wchar_t label[] = {static_cast<wchar_t>(input[2 * i]), static_cast<wchar_t>(input[2 * i + 1]), 0};
    const wchar_t* next = label;
    asc::std::mbstate_t state{};
    const auto bytes = asc::std::wcsrtombs(nullptr, &next, 0, &state);
    output[i] = bytes == static_cast<asc::std::size_t>(-1) ? -1 : static_cast<int>(bytes);
}
```

## Related APIs

- [API list for this header](asc_std_cwchar.md)
