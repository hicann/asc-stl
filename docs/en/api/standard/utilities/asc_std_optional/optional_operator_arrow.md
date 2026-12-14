# asc::std::optional::`operator-`>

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

Header: `<asc/std/optional>`.

`asc::std::optional::operator->` returns a pointer that can be used to access members of the pointed-to object.

Standard semantics reference: [cppreference `optional`](https://en.cppreference.com/w/cpp/header/optional).

## Function Prototype

Member of: [`asc::std::optional`](optional.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside class asc::std::optional; template parameters and other members are provided by the owning class.
constexpr T* operator->() noexcept;
```

### Prototype 2

```cpp
// Excerpt of the declaration inside class asc::std::optional; template parameters and other members are provided by the owning class.
constexpr const T* operator->() const noexcept;
```

## Parameters

### Parameters of Prototype 1

No parameters.

### Parameters of Prototype 2

No parameters.

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `T*` | Returns a pointer through which members of the currently pointed-to object can be accessed. |
| Prototype 2 | `const T*` | Returns a pointer through which members of the currently pointed-to object can be accessed. |

## Constraints

- T must be an ordinary non-reference object type.
- Host follows the valid C++17 operations.
- The operations that construction, assignment, invocation, and swap rely on must not throw on the device side.
- The returned reference, pointer, or non-owning wrapper does not extend the lifetime of the referenced object. The caller must ensure the object is still alive when used; it must not be accessed after the object is destroyed or after the lifetime of its value storage ends.

## Example

### SIMT · Read a member of an optional descriptor

Each record provides one nonnegative work parameter. Emit the configuration after the operation. One thread handles each record. Input `[[0],[4],[8]]` gives `[[0],[4],[8]]`.

```cpp
#include <asc/std/optional>
#include <asc/std/cstddef>

__global__ void tile_optional_operator_arrow(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    struct Tile { int width; };
    const asc::std::optional<Tile> tile(Tile{raw});
    output[i] = tile->width;
}
```

## Related APIs

- [`asc::std::optional`](optional.md)
- [API list for this header](asc_std_optional.md)
