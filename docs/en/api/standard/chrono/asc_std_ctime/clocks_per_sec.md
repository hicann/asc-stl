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

### Host · Convert host packing CPU time to seconds

Read the process CPU clock around packing work, check the checksum, and convert ticks to seconds using `CLOCKS_PER_SEC`. Device hardware counters have their own time base.

```cpp
#include <asc/std/ctime>

bool measure_pack_cpu()
{
    const auto begin = asc::std::clock();
    volatile unsigned checksum = 0;
    for (unsigned i = 0; i < 64; ++i) {
        checksum = checksum + i;
    }
    const auto end = asc::std::clock();
    if (begin == static_cast<asc::std::clock_t>(-1) || end < begin) {
        return false;
    }
    const double seconds = static_cast<double>(end - begin) / CLOCKS_PER_SEC;
    return seconds >= 0.0 && checksum == 2016;
}
```

## Related APIs

- [API list for this header](asc_std_ctime.md)
