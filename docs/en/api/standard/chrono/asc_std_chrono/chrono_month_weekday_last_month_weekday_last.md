# asc::std::chrono::month_weekday_last::month_weekday_last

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

`asc::std::chrono::month_weekday_last::month_weekday_last` initializes a `month_weekday_last` object according to the construction forms listed on this page.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

### Prototype 1

```cpp
constexpr month_weekday_last(const chrono::month& month_value, const chrono::weekday_last& weekday_value) noexcept;
```

### Prototype 2

```cpp
constexpr month_weekday_last(const month_weekday_last& month_value);
```

### Prototype 3

```cpp
constexpr month_weekday_last(month_weekday_last&& month_value);
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `month_value` | Input | The month value, with 1 to 12 denoting January to December. |
| `weekday_value` | Input | The last-weekday-of-month description (weekday_last), specifying the last given weekday of that month. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `month_value` | Input | The month_weekday_last object used for copy construction. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `month_value` | Input | The month_weekday_last object used for move construction; the implicit move of these scalar fields preserves the source field values. |

## Return Value

No return value.

## Constraints

- Operations on calendar fields and timekeeping values are available on Host and in supported AI Core programming modes; date validity is determined by the corresponding `ok()` member.

## Example

Each schedule record supplies month, weekday in that order. Extract the weekday field for dispatch. Inputs [2, 4, 2, 5, 11, 0] produce [4, 5, 0] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_month_weekday_last_month_weekday_last(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned month = static_cast<unsigned>(input[2 * row]);
    const unsigned weekday = static_cast<unsigned>(input[2 * row + 1]);
    using Rule = asc::std::chrono::month_weekday_last;
    Rule rule{asc::std::chrono::month{month} / asc::std::chrono::weekday{weekday}[asc::std::chrono::last]};
    output[row] = static_cast<int>(rule.weekday_last().weekday().c_encoding());
}
```

## Related APIs

- [API list for this header](asc_std_chrono.md)
