# 寄存器与 UB 的位运算

## 产品支持情况

- Ascend 950PR、950DT 系列。

## 功能说明

头文件为 `<asc/bit>`。同名操作可作用于向量寄存器或 UB 视图。pack_bits 和 unpack_bits 改变寄存器里元素的排列。

## 函数原型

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

## 参数说明

| 参数 | 说明 |
| --- | --- |
| x、y、input | 输入元素。移位操作的第二个输入是每个元素的移位量。 |
| `dst`、`scratch` | 结果写入 `dst`。`scratch` 是临时字节视图，这些重载可传空视图。 |
| active | 选择参与的向量元素。 |
| To、From、source、part | 目标类型、源类型和源寄存器。part 为 0 选择低部，示例用 1 选择高部。 |

## 返回值说明

寄存器重载返回结果向量。UB 重载将结果写入 `dst` 并返回状态。视图长度不一致，或移位量为负或不小于元素位宽时，返回 `invalid_argument`。在 AIC 上调用 UB 重载返回 `unsupported`。

## 约束说明

使用支持的整数寄存器类型和匹配的掩码。UB 输入与输出长度须相等，移位量须在元素位宽内。寄存器接口依赖 <asc/simd_types>，UB 接口依赖 <asc/memory>。

## 调用示例

`register_bits` 在 SIMD VF 中选中前 32 个元素，以零为移位量并检查两个打包位置。`ub_bits` 在 AIV 控制段对等长的 UB 视图调用六个重载，y 中的移位量须小于 32。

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

**预期结果**　给 `register_bits` 至少 128 个 unsigned 元素。若 data[0..31] 为 1 到 32，则 data[64..95] 也为 1 到 32。给 `ub_bits` 的 x、y 分别为 {6, 8}、{1, 2} 时，返回 true，最后一次右移将 {3, 2} 写入 dst。

## 关联API

- [本头文件的接口列表](../device_apis.md)
