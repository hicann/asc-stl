# asc::std::inplace_vector::push_back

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

Include `<asc/std/inplace_vector>`.

`asc::std::inplace_vector::push_back` appends one element by copy or move construction.

## Function Prototype

The declarations below belong to [`inplace_vector<T, Capacity>`](inplace_vector.md).

### Prototype 1

```cpp
constexpr reference push_back(const T& value);
```

### Prototype 2

```cpp
constexpr reference push_back(T&& value);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Overload 1 copies a const lvalue. Overload 2 moves from an rvalue. |

## Return Value

Returns a reference of type `T&` to the appended element on success.

## Constraints

- Available since C++17 only in a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. Leave `asc_stl_lib_disable_exceptions` undefined. Freestanding builds, AI Core SIMD, pure SIMT and mixed BiSheng translation units do not provide this member.
- A full container throws `std::bad_alloc` before constructing an element. An exception from copy or move construction propagates and leaves the size unchanged. The move operation determines the state of an rvalue argument.
- A successful append preserves references and iterators to existing elements and invalidates the previous past-the-end iterator. Use `try_push_back` to receive an empty result when the container is full.

## Example

Append two scores and update the second through the returned reference. The third append exceeds capacity and leaves the scores at 7 and 10.

```cpp
#include <asc/std/inplace_vector>
#include <new>

int main()
{
    asc::std::inplace_vector<int, 2> scores;
    const int first = 7;
    scores.push_back(first);
    scores.push_back(9) += 1;
    try {
        scores.push_back(12);
    } catch (const std::bad_alloc&) {
        return scores.size() == 2 && scores[0] == 7 && scores[1] == 10 ? 0 : 1;
    }
    return 2;
}
```

## Related APIs

- [`try_push_back`](inplace_vector_try_push_back.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [Header API list](asc_std_inplace_vector.md)
