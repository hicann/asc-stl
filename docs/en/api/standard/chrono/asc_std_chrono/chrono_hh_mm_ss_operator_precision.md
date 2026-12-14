# asc::std::chrono::hh_mm_ss::operator precision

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

Header: `<asc/std/chrono>`.

`asc::std::chrono::hh_mm_ss::operator precision` is provided by `<asc/std/chrono>` and restores the hours-minutes-seconds decomposition into a total duration at precision. The interface follows the semantics of the corresponding C++ standard facility; the language modes and call sites of ASC-STL are governed by the declarations on this page.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

The enclosing class is [`hh_mm_ss<Duration>`](chrono_hh_mm_ss.md); Duration is provided by that class.

```cpp
[[nodiscard]] explicit constexpr operator precision() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `precision` | The duration composed from this object's sign and its hours, minutes, seconds, and fractional seconds. |

## Constraints

- The conversion result is equivalent to to_duration(), combining the sign, hours, minutes, seconds, and fractional seconds at precision; if the original period cannot be exactly represented by precision, the result may lose fractional precision.

## Example

Each record supplies a known millisecond count. Reassemble the fields as signed milliseconds. Inputs [3661234, -2500, 0] produce [3661234, -2500, 0] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_hh_mm_ss_operator_precision(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Parts = asc::std::chrono::hh_mm_ss<asc::std::chrono::milliseconds>;
    const Parts parts{asc::std::chrono::milliseconds{input[row]}};
    const Parts::precision interval = static_cast<Parts::precision>(parts);
    output[row] = static_cast<int>(interval.count());
}
```

## Related APIs

- [API list for this header](asc_std_chrono.md)
