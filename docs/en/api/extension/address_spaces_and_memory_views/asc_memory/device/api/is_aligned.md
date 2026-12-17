# `asc::is_aligned`

## Product support

C++17 / C++20.

## Description

Test whether an integer or pointer address is a multiple of a positive alignment.

Header `<asc/memory>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class Integer,
    asc::std::enable_if_t<
        asc::std::is_integral_v<Integer> && !asc::std::is_same_v<Integer, bool> && sizeof(Integer) <= 8, int> = 0>
constexpr bool is_aligned(Integer value, Integer alignment) noexcept;

template <class T, asc::std::enable_if_t<!asc::std::is_function_v<T>, int> = 0>
constexpr bool is_aligned(T* pointer, asc::std::size_t alignment) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `value` | Value at this position or scalar to broadcast or convert. |
| `alignment` | Positive alignment in the same units as the value being checked. |
| `pointer` | Pointer or integer address to query or convert. |

## Return value

True for an aligned value. Zero alignment or a negative integer address yields false.

## Constraints

To reconstruct a pointer, use the same space that produced its integer address. is_aligned returns false for zero alignment. Its integral overload requires the same integer type for both arguments.

## Example

```cpp
#include <asc/memory>

bool can_copy_block(const float* src, asc::std::size_t bytes)
{
    return asc::is_aligned(src, 32) && asc::is_aligned(bytes, asc::std::size_t{32});
}
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__memory/address_space.h)
- [Address spaces, alignment and temporary storage](../address.md)
