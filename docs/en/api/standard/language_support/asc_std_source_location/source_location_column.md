# asc::std::source_location::column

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

`asc::std::source_location::column` returns the column of the source location.

Standard semantics reference: [cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location).

## Function Prototype

Member of: [`asc::std::source_location`](source_location.md).

```cpp
[[nodiscard]] constexpr uint_least32_t column() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `uint_least32_t` | Returns the column of the source location. |

## Constraints

A default-constructed location returns zero. Explicit values are preserved. If the column builtin is unavailable, automatic capture uses zero for the column.

## Example

### SIMT · Map rule failures to columns in a model description

The generated operator retains the original columns of two constraints on line 18 of a rule file. Status codes `[0, 2, 1]` produce columns `[0, 19, 7]`, with 0 indicating success. These columns are supplied explicitly. Compiler support determines the column available from default capture. Cover `count` records with a one-dimensional grid and use separate buffers.

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

__global__ void map_rule_columns(const int* values, unsigned* audit, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr auto pad_rule = asc::std::source_location::current("tile.rules", "pad", 18, 7);
    constexpr auto stride_rule = asc::std::source_location::current("tile.rules", "stride", 18, 19);
    const int code = values[i];
    audit[i] = code == 1 ? pad_rule.column() : (code == 2 ? stride_rule.column() : 0);
}
```

## Related APIs

- [`asc::std::source_location`](source_location.md)
- [API list for this header](asc_std_source_location.md)
