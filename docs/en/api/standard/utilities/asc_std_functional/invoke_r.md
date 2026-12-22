# asc::std::invoke_r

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

Header: `<asc/std/functional>`.

`asc::std::invoke_r` invokes according to the standard INVOKE rules and converts the result to the specified type.

Standard semantics reference: [cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional).

## Function Prototype

```cpp
namespace asc::std {
template<class Ret, class Fn, class ...Args> constexpr Ret invoke_r(Fn&& function, Args&&... arguments) noexcept(is_nothrow_invocable_r_v<Ret, Fn, Args...>);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Ret` | The call result type to convert to; when it is void, the call is only performed and its return value is discarded. |
| `Fn` | The type of the function, function pointer, member pointer, or function object to be invoked. |
| `Args` | The list of argument types passed to the constructor or the callable object. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `function` | Input/Output | A reference to the object used to "invoke according to the standard INVOKE rules and convert to the specified result type"; the referenced object must remain valid for the duration of the call. |
| `arguments` | Input/Output | The list of arguments forwarded to object construction or the function call. |

## Return Value

| Return type | Description |
| --- | --- |
| `Ret` | Returns the result of invoking the function object with the selected arguments. |

## Constraints

- Standard callable objects and member pointer forms are supported.
- If `Ret` is a reference, the call must return a reference that binds directly to the original object or a base subobject. A result returned by value or converted through a temporary cannot be returned by reference. The caller must keep the referenced object alive.
- invoke_r is an interface provided as a C++23 backport.

## Example

### SIMT programming: Invoke a zero-point correction member

The descriptor stores the quantization zero point. Invoke its correction member through a pointer and subtract the zero point from the sample.

```cpp
#include <asc/std/functional>

namespace functional_invoke_r {
struct Calibration {
    int zero;
    CANN_ASC_STL_API int center(int x) const noexcept { return x - zero; }
};

CANN_ASC_STL_API int apply(int x, int y)
{
    const Calibration channel{y};
    return asc::std::invoke_r<int>(&Calibration::center, channel, x);
}
}

__global__ void apply_invoke_r(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_invoke_r::apply(input[i], parameter[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_functional.md)
