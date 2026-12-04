# ::operator new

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

Header: `<asc/std/new>`.

The global placement `operator new` returns the storage address provided by the caller for explicit object construction; the interface does not allocate memory.

Standard semantics reference: [cppreference `new`](https://en.cppreference.com/w/cpp/header/new).

## Function Prototype

```cpp
void* operator new(__SIZE_TYPE__, void* ptr) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| Unnamed `size_t` | Input | Requested size of the object in bytes. The function returns the supplied address without allocating this many bytes. |
| `ptr` | Input | A `void*` pointing to caller-provided storage, large enough for the object and aligned for its type. |

## Return Value

| Return type | Description |
| --- | --- |
| `void*` | Returns the placement storage address provided by the caller. |

## Constraints

- Provides placement object lifetime interfaces and interfaces without dynamic allocation.

Calling ::operator new(size, ptr) directly returns ptr. A placement new expression then constructs an object in that storage. Explicitly destroy objects that need destruction before reusing or returning the storage. The scope owns the local byte buffer.

## Example

The kernel writes 4 integers to `out` in global memory. The first argument is a byte count. The second is a void* to storage with enough space and alignment for record. Calling the function returns that address. The placement new expression starts the object lifetime there. After ending the first lifetime, construct the second record in the same storage and use launder to read −4. Expected output: `[1, 7, 1, -4]`.

```cpp
#include <asc/std/new>

namespace s = asc::std;

struct record { const int value; };

extern "C" __global__ __vector__ void example_new_operator_new(__gm__ int* out)
{
    alignas(record) unsigned char storage[sizeof(record)];
    void* address = static_cast<void*>(storage);
    void* returned = ::operator new(sizeof(record), address);
    out[0] = returned == address;
    auto* first = ::new (returned) record{7};
    out[1] = first->value;
    first->~record();
    auto* second = ::new (address) record{-4};
    out[2] = static_cast<void*>(second) == address;
    out[3] = s::launder(first)->value;
    second->~record();
}
```

## Related APIs

- [API list for this header](asc_std_new.md)
