# asc::std::chrono::duration::`operator%=`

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

`asc::std::chrono::duration::operator%=` processes the current object and the operand according to the rules of the available operators for `duration`.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

Member of: [`asc::std::chrono::duration`](chrono_duration.md).

### Prototype 1

```cpp
// Declaration excerpt from inside the asc::std::chrono::duration class; template parameters and other members are provided by the enclosing class.
constexpr duration<Rep, Period>& operator%=(const duration<Rep, Period>& divisor);
```

### Prototype 2

```cpp
// Declaration excerpt from inside the asc::std::chrono::duration class; template parameters and other members are provided by the enclosing class.
constexpr duration<Rep, Period>& operator%=(const rep& scalar);
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `divisor` | Input | Provides the object reference used by "process the current object and the operand according to the rules of the available operators for `duration`"; the referenced object must remain valid during the call. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `scalar` | Input | Provides the object reference used by "process the current object and the operand according to the rules of the available operators for `duration`"; the referenced object must remain valid during the call. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `duration<Rep, Period> &` | Returns an object reference; the referenced object must remain valid for as long as the reference is used. |
| Prototype 2 | `duration<Rep, Period> &` | Returns an object reference; the referenced object must remain valid for as long as the reference is used. |

## Constraints

- The scalar form uses a rep count; the duration form uses counts of the same duration type.
- rep must support `%=`; built-in floating-point counts do not support modulo.
- For integral counts, the converted divisor must be nonzero and the quotient must fit the arithmetic type for both division and remainder. Assertions check both conditions. Without assertions, a zero divisor is still treated as `1`.
- Must not be called when the signed minimum value divided by -1 is not representable; the result and intermediate values must be representable.

## Example

Each record supplies a known millisecond count. Report the signed subsecond remainder. Inputs [1500, 2500, -1500] produce [500, 500, -500] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_duration_operator_modulo_assign(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Window = asc::std::chrono::milliseconds;
    Window ticks{input[row]};
    ticks %= Window{1000};
    output[row] = static_cast<int>(ticks.count());
}
```

## Related APIs

- [`asc::std::chrono::duration`](chrono_duration.md)
- [API list for this header](asc_std_chrono.md)
