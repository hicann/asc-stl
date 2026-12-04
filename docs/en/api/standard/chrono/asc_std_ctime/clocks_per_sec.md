# CLOCKS_PER_SEC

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

Header: `<asc/std/ctime>`.

`CLOCKS_PER_SEC` gives the processor clock count units per second.

Standard semantics reference: [cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime).

## Declaration

Host directly uses the platform definition given by `<time.h>`, and its value must not be assumed to be 1 GHz.

When the macro is not predefined on the device side, ASC-STL provides the following default definition:

```cpp
#define CLOCKS_PER_SEC 1000000000L
```

## Constraints

The device header supplies the default only when the macro is undefined. The value can vary across environments. To interpret readings from a device counter, establish the time base of that counter.

## Example

The kernel writes 2 integers to `out` in global memory. This numeric macro takes no arguments. Check that the declared ticks per second is positive, then convert twice that count back to two seconds in the declared units. The device header supplies 1000000000L when no prior definition exists. This calculation does not measure a hardware frequency. Expected output: `[1, 2]`.

```cpp
#include <asc/std/ctime>

extern "C" __global__ __vector__ void example_ctime_clocks_per_sec(__gm__ int* out)
{
    constexpr long ticks_per_second = CLOCKS_PER_SEC;
    out[0] = ticks_per_second > 0;
    out[1] = static_cast<int>((2 * ticks_per_second) / ticks_per_second);
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
