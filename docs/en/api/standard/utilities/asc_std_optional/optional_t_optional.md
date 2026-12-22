# asc::std::optional<T&>::optional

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

`asc::std::optional<T&>::optional` initializes an `optional<T&>` object with the construction forms listed on this page.

Standard semantics reference: [cppreference `optional`](https://en.cppreference.com/w/cpp/header/optional).

## Function Prototype

### Prototype 1

```cpp
// Excerpt of the declaration inside class asc::std::optional<T&>; template parameters and other members are provided by the owning class.
constexpr optional() noexcept;
```

### Prototype 2

```cpp
// Excerpt of the declaration inside class asc::std::optional<T&>; template parameters and other members are provided by the owning class.
template<class U> constexpr optional(U& value) noexcept;
```

### Prototype 3

```cpp
// Excerpt of the declaration inside class asc::std::optional<T&>; template parameters and other members are provided by the owning class.
constexpr optional(asc::std::nullopt_t) noexcept;
```

### Prototype 4

```cpp
// Excerpt of the declaration inside class asc::std::optional<T&>; template parameters and other members are provided by the owning class.
constexpr optional(const asc::std::optional<T&>&) noexcept;
```

## Parameters

### Parameters of Prototype 1

No parameters.

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input/Output | The object being bound; the new optional holds a reference to it, and the object's lifetime must cover the optional's period of use. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `asc` | Input | The nullopt_t empty-state tag (the nullopt constant); constructs an empty optional holding no reference. |

### Parameters of Prototype 4

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `parameter 1` | Input | The source optional<T&> of the copy; the new object binds to the same target it references. |

## Return Value

No return value.

## Constraints

- `U` and `T` must be the same after removing cv qualifiers, and `U*` must convert implicitly to `T*`. Bind only to an lvalue that remains alive for the duration of the binding.
- Borrowed-pointer semantics are adopted; conversions that easily produce dangling references are not provided.

## Example

### SIMT · Construct an optional alias for a work slot

Input 1 binds the reference to a local work slot and 0 leaves it unbound. The referenced object outlives use of the optional. One thread handles each record. Input `[[1],[0]]` gives `[[4],[-1]]`.

```cpp
#include <asc/std/optional>
#include <asc/std/cstddef>

__global__ void tile_optional_t_optional(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    int scratch = 4;
    asc::std::optional<int&> slot = raw ? asc::std::optional<int&>(scratch) : asc::std::optional<int&>{};
    output[i] = slot ? *slot : -1;
}
```

## Related APIs

- [API list for this header](asc_std_optional.md)
