# asc::std::launder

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

Header: `<asc/std/new>`. Including only `<asc/std/memory>` does not provide this function.

`asc::std::launder` obtains a pointer usable for accessing the new object after an object lifetime transition.

Standard semantics reference: [cppreference `launder`](https://en.cppreference.com/w/cpp/utility/launder).

## Function Prototype

```cpp
namespace asc::std {
template<class T> constexpr T* launder(T* pointer) noexcept;
}
```

This single template has been provided since C++17 and can be used in the corresponding pointer domains of Host, AI Core SIMD programming, and AI Core SIMT programming.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Pointed-to object type, optionally `const` or `volatile`. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `pointer` | Input | A `T*` to the address of a live object of type `T`, allowing different `const` or `volatile` qualifiers. |

## Return Value

| Return type | Description |
| --- | --- |
| `T*` | A pointer to the currently live object at the same storage address. |

## Constraints

- Before the call, a type-compatible live object must already exist at the given address and the storage reachability conditions must hold; this function allocates no storage and starts no object lifetime.
- The returned pointer's usable period is limited by the lifetimes of the current object and the underlying storage; after destroying the object it must not be used for access again.
- The header and the pointer's execution location and address space must match; this call performs no GM/UB address-space conversion.

T must be an object type and may be const or volatile. The address must hold a live object of a similar type. Null, void and function pointers are unsuitable, and the result cannot provide access to bytes unreachable through the argument.

## Example

Run on one AI Core with room for 4 int values at out in global memory. Construct a record containing 3, end its lifetime, then construct one containing 7 at the same address. Pass the original address as record* and const record*. Both results refer to the live replacement, and the latter retains const. The volatile and const volatile pointer cases also recover the same address. Expected output: `[3, 1, 7, 7]`.

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;
struct record { const int value; };

extern "C" __global__ __vector__ void example_new_launder(__gm__ int* out)
{
    alignas(record) unsigned char storage[sizeof(record)];
    void* address = static_cast<void*>(storage);
    record* old = ::new (address) record{3};
    const record* read = old;
    out[0] = old->value;
    old->~record();
    record* live = ::new (address) record{7};
    record* updated = s::launder(old);
    const record* updated_read = s::launder(read);
    static_assert(s::is_same_v<decltype(s::launder(read)), const record*>);
    volatile record* observed = old;
    const volatile record* observed_read = old;
    out[1] = updated == live && updated_read == live
        && s::launder(observed) == live && s::launder(observed_read) == live;
    out[2] = updated->value;
    out[3] = updated_read->value;
    live->~record();
}
```

## Related APIs

- [API list for this header](asc_std_new.md)
