# asc::std::source_location::function_name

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

Header: `<asc/std/source_location>`.

`asc::std::source_location::function_name` returns the function name stored in the source location.

Standard semantics reference: [cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location).

## Function Prototype

Member of: [`asc::std::source_location`](source_location.md).

```cpp
[[nodiscard]] constexpr const char* function_name() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `const char *` | Returns the stored name pointer. Its validity depends on the underlying string storage. An explicitly supplied null pointer is returned as null. |

## Constraints

The default name points to an empty string. Check for null before reading characters if the caller supplied nullptr. Copying a location copies the pointer value, so a caller-supplied string must still be valid when read.

## Example

### SIMT · Write the validator name in failed records

Allocate a 16-byte diagnostic slot per gain. A positive gain writes the empty string. A nonpositive gain writes at most 15 characters of the compiler-provided function name and a terminator. With BiSheng, `[2, 0]` produces `""` and `"check_gain"` for this kernel. Cover `count` records with a one-dimensional grid and use separate buffers.

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

__global__ void check_gain(const int* values, char* names, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char* slot = names + 16 * i;
    const char* name = asc::std::source_location::current().function_name();
    unsigned written = 0;
    if (values[i] <= 0) {
        while (written < 15 && name[written]) {
            slot[written] = name[written];
            ++written;
        }
    }
    slot[written] = '\0';
}
```

## Related APIs

- [`asc::std::source_location`](source_location.md)
- [API list for this header](asc_std_source_location.md)
