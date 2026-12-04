# asc::std::mbstate_t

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

Header: `<asc/std/cuchar>`, `<asc/std/cwchar>`.

`asc::std::mbstate_t` holds the multibyte character conversion state; Host and the device side each use their own state representation.

The availability of this interface is Host (full interface), device side (C locale-related interfaces).

Standard semantics reference: [cppreference `cuchar`](https://en.cppreference.com/w/cpp/header/cuchar).

## Declaration

Host uses the state type from the system standard library:

```cpp
namespace asc::std {
using ::std::mbstate_t;
}
```

The device side uses the following standalone state type:

```cpp
namespace asc::std {
struct mbstate_t {
    unsigned int state = 0;
};
}
```

## Constraints

- Host uses the system multibyte conversion state type; initialize it with `{}` before the first conversion and keep the object across consecutive calls for the same character sequence.
- The device side uses stateless single-byte conversion; `mbstate_t` is retained for interface compatibility and does not indicate support for arbitrary locales or multibyte continuation.

## Example

The kernel writes 7 integers to `out` in global memory. Value-initialize an mbstate_t and pass its address to successive calls. The character 7 consumes one byte and has code unit 55. A null input pointer resets the device state, writes a null code unit, and returns zero. The same state can then decode the original character again. The device-specific state has an unsigned int member. Setting it to 7 makes the distinction observable. Non-null input with zero length preserves the state, and the subsequent null input resets it to zero. Expected output: `[1, 55, 0, 0, 1, 1, 1]`.

```cpp
#include <asc/std/cuchar>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cuchar_mbstate_t(__gm__ int* out)
{
    s::mbstate_t state{};
    const char text[] = {'7'};
    char32_t unit = U'?';
    out[0] = static_cast<int>(s::mbrtoc32(&unit, text, 1, &state));
    out[1] = static_cast<int>(unit);
    out[2] = static_cast<int>(s::mbrtoc32(&unit, nullptr, 0, &state));
    out[3] = static_cast<int>(unit);
    out[4] = static_cast<int>(s::mbrtoc32(&unit, text, 1, &state));
    state.state = 7;
    const auto rejected = s::mbrtoc32(&unit, text, 0, &state);
    out[5] = rejected == static_cast<s::size_t>(-2) && state.state == 7;
    s::mbrtoc32(nullptr, nullptr, 0, &state);
    out[6] = state.state == 0;
}
```

## Related APIs

- [API list for this header](asc_std_cuchar.md)
