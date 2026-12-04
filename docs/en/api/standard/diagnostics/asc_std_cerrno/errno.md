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

## Host Example

Save the error number for this thread, clear it, check it and restore the saved value.

```cpp
#include <asc/std/cerrno>

bool example()
{
    const int saved = errno;
    errno = 0;
    const bool cleared = errno == 0;
    errno = saved;
    return cleared;
}
```

## Example

`out` points to global memory with room for one `int`. There is no writable errno object on the device. Before division, this kernel checks the divisor and returns EDOM in the caller’s status slot. Expected output: `[33]`.

```cpp
#include <asc/std/cerrno>

extern "C" __global__ __vector__ void example_cerrno_errno(__gm__ int* out)
{
    const int divisor = 0;
    out[0] = divisor == 0 ? EDOM : 0;
}
```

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
