# errno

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

On the host, `<asc/std/cerrno>` exposes `errno` as a modifiable `int` lvalue. Check for failure as documented by the function you called before reading the code. A successful call can leave an old value in place.

## Declaration

Host obtains the errno macro of the platform `<cerrno>` through the public header; the concrete expansion is decided by the platform, and ASC-STL does not define an extra function for obtaining the errno address.

```cpp
#include <asc/std/cerrno>
```

## Constraints

- errno state can only be used on Host; it is managed by the platform C library and is usually thread-local state.
- The device side provides only the three error code constants EDOM, EILSEQ, and ERANGE, and does not provide the errno object.
- Interpret the error code only when the failure condition agreed by the specific C interface holds; when older errors need to be distinguished, the caller clears it to zero first.

## Example

### Parse a tile width on the host

Before launching the kernel, read a decimal width from a null-terminated configuration string. Valid widths are 1 through 1024. Clear `errno` before `std::strtol` so an overflow in this conversion can be distinguished from a previous error in the calling thread.

```cpp
#include <asc/std/cerrno>
#include <cstdlib>

unsigned parse_tile_width(const char* text)
{
    char* end = nullptr;
    errno = 0;
    const long width = std::strtol(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0' || width < 1 || width > 1024) {
        return 0;
    }
    return static_cast<unsigned>(width);
}
```

Input `"64"` returns 64. Input `"64x"` returns 0 because a trailing character was left unread. A decimal integer outside the range of `long` causes `std::strtol` to set `ERANGE` and also returns 0. For device error reporting, see the per-element status buffer in [EDOM](edom.md).

Assigning to errno on the device must fail compilation.

```cpp
#include <asc/std/cerrno>

extern "C" __global__ __vector__ void rejected_example_cerrno_errno(__gm__ int* out)
{
    errno = EDOM;
    out[0] = errno;
}
```

## Related APIs

- [API list for this header](asc_std_cerrno.md)
