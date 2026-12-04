# Register and UB bit operations

## Product Support

- Ascend 950PR and 950DT series.

## Description

Include `<asc/bit>`. Bitwise operations accept vector registers or UB views. Packing and unpacking change the positions of elements in registers.

## Function Prototype

```cpp
namespace asc {
template <class T>
__simd_callee__ vector_value<T> bit_and(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;
template <class T>
__aicore__ status bit_and(
    asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y, asc::std::span<__ubuf__ asc::std::byte> scratch) noexcept;
template <class T>
__simd_callee__ vector_value<T> bit_or(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;
template <class T>
__aicore__ status bit_or(
    asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y, asc::std::span<__ubuf__ asc::std::byte> scratch) noexcept;
template <class T>
__simd_callee__ vector_value<T> bit_xor(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;
template <class T>
__aicore__ status bit_xor(
    asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y, asc::std::span<__ubuf__ asc::std::byte> scratch) noexcept;
template <class T>
__simd_callee__ vector_value<T> shift_left(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;
template <class T>
__aicore__ status shift_left(
    asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y, asc::std::span<__ubuf__ asc::std::byte> scratch) noexcept;
template <class T>
__simd_callee__ vector_value<T> shift_right(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;
template <class T>
__aicore__ status shift_right(
    asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ const T> y, asc::std::span<__ubuf__ asc::std::byte> scratch) noexcept;
template <class T>
__simd_callee__ vector_value<T> bit_not(vector_value<T> x, vector_mask active) noexcept;
template <class T>
__aicore__ status bit_not(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte> scratch) noexcept;

template <class To, class From>
__simd_callee__ vector_value<To> pack_bits(vector_value<From> source, unsigned part, vector_mask active) noexcept;
template <class To, class From>
__simd_callee__ vector_value<To> unpack_bits(
    vector_value<From> source, unsigned part, vector_mask active) noexcept;
}  // namespace asc
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| x, y, input | Input elements. The second operand of a shift gives each element's shift distance. |
| dst, scratch | Destination and temporary byte view. These overloads accept an empty scratch view. |
| active | Selects the vector elements that participate. |
| To, From, source, part | Destination and source types, source register, and part selector. Use 0 for the low part and 1 for the high part. |

## Return Value

Register operations return a vector. UB operations write to dst and return a status. Mismatched view sizes and negative or out-of-range shift distances return `invalid_argument`. The UB overloads return `unsupported` on AIC.

## Constraints

Use supported integer register types and matching masks. UB input and output views must have equal lengths. Shift distances must be smaller than the element width. These examples use the experimental SIMD types and memory headers.

## Example

The vector function selects the first 32 elements, shifts by zero and exercises both packing positions. The AIV control function applies six operations to equal-length UB views with shift distances below 32.

```cpp
#include <asc/bit>
#include <kernel_operator.h>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void register_bits(__ubuf__ unsigned* data)
{
    using U16 = asc::std::uint16_t;
    asc::std::span<__ubuf__ const unsigned> src(data, 64);
    asc::std::span<__ubuf__ unsigned> dst(data + 64, 64);
    auto m = asc::first_n_mask<unsigned>(32);
    auto x = asc::load_vector(src, 0, 1, m);
    auto zero = asc::bit_xor(x, x, m);
    auto ones = asc::bit_or(x, asc::bit_not(x, m), m);
    auto bits = asc::bit_and(x, ones, m);
    auto y = asc::shift_right(asc::shift_left(bits, zero, m), zero, m);
    auto halves = asc::first_n_mask<U16>(128);
    auto lo = asc::pack_bits<U16>(y, 0, halves);
    auto hi = asc::pack_bits<U16>(y, 1, halves);
    auto a = asc::unpack_bits<unsigned>(lo, 0, m);
    auto b = asc::unpack_bits<unsigned>(hi, 1, m);
    asc::store_vector(dst, 0, 1, asc::bit_and(a, b, m), m);
}

__aicore__ bool ub_bits(asc::std::span<__ubuf__ unsigned> dst, asc::std::span<__ubuf__ const unsigned> x,
                        asc::std::span<__ubuf__ const unsigned> y)
{
    asc::std::span<__ubuf__ asc::std::byte> tmp;
    return asc::bit_and(dst, x, y, tmp).success() &&
           asc::bit_or(dst, x, y, tmp).success() &&
           asc::bit_xor(dst, x, y, tmp).success() &&
           asc::bit_not(dst, x, tmp).success() &&
           asc::shift_left(dst, x, y, tmp).success() &&
           asc::shift_right(dst, x, y, tmp).success();
}
#endif
```

Provide at least 128 unsigned elements to `register_bits`. With values 1 through 32 at offsets 0 through 31, offsets 64 through 95 receive 1 through 32. For `ub_bits`, use inputs [6, 8] and [1, 2]. The function returns true and the final right shift writes [3, 2].

## Related APIs

- [Device API list](../device_apis.md)
