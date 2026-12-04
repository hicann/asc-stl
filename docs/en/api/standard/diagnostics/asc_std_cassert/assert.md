# assert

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

Include `<asc/std/cassert>`.

`assert(expression)` checks an expression that can be used as a Boolean condition. With assertions enabled, a true condition lets execution continue. A false condition reports an assertion failure and aborts the process on the host through the system’s `<assert.h>`. On the device it stops the current kernel.

## Declaration

The macro takes one condition and yields a `void` expression. Its call syntax is shown below.

```cpp
assert(expression)
```

## Constraints

Each inclusion of `<asc/std/cassert>` uses the current definition of `NDEBUG`. After changing `NDEBUG`, include the header again to configure subsequent assertions. An enabled assertion evaluates its condition once. Defining `NDEBUG` skips the condition entirely. Keep assignments and calls needed for normal execution outside the assertion. Enclose a condition containing a top-level comma in parentheses.

## Example

For a single-core launch, `out` must hold at least 2 `int` values. Without NDEBUG, the first expression increments evaluations to one and succeeds. With NDEBUG it is skipped, leaving zero. The mode-specific check writes one in either build. The second condition is true and 12 divided by 4 gives three. The counter is used only to observe evaluation. Expected output: `[1, 3]`.

```cpp
#include <asc/std/cassert>

extern "C" __global__ __vector__ void example_cassert_assert(__gm__ int* out)
{
    int evaluations = 0;
    assert(++evaluations == 1);
    #if defined(NDEBUG)
    out[0] = evaluations == 0;
    #else
    out[0] = evaluations == 1;
    #endif
    const int samples = 4;
    assert(samples > 0);
    out[1] = 12 / samples;
}
```


## Related APIs

- [API list for this header](asc_std_cassert.md)
