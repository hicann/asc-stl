# asc::std::counting_semaphore::max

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

Header: `<asc/std/semaphore>`.

`asc::std::counting_semaphore::max` returns the maximum value allowed by this type.

Standard semantics reference: [cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore).

## Function Prototype

Member of: [`asc::std::counting_semaphore`](counting_semaphore.md).

```cpp
static constexpr long long max() noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `long long` | Returns the maximum value allowed by this type. |

## Constraints

Call the static member `max()` directly in host or AI Core SIMT code. No synchronization object is required.

## Example

Launch one SIMT thread with room for four ints in global memory at out. max() returns long long. The binary alias has capacity one. Explicit template arguments 3 and 0 give capacities three and zero. Omitting the template argument selects INT_MAX, so the last comparison writes one. Expected output: `[1, 3, 0, 1]`.

```cpp
#include <asc/std/semaphore>

namespace s = asc::std;

extern "C" __global__ void example_semaphore_counting_semaphore_max(int* out)
{
    out[0] = static_cast<int>(s::binary_semaphore::max());
    out[1] = static_cast<int>(s::counting_semaphore<3>::max());
    out[2] = static_cast<int>(s::counting_semaphore<0>::max());
    out[3] = s::counting_semaphore<>::max() == INT_MAX;
}
```

## Related APIs

- [`asc::std::counting_semaphore`](counting_semaphore.md)
- [API list for this header](asc_std_semaphore.md)
