# Address spaces, alignment and temporary storage

## Product support

Ascend 950PR and 950DT.

## Description

AIV control code can inspect the address-space qualifier on a span element. SIMT threads can test a generic pointer with is_gm_address or is_ub_address. temporary_storage_ref records a pointer, its byte count and its memory space.

## Declaration

```cpp
namespace asc {
enum class memory_space { host, global, unified_buffer, local };
template<class T> struct memory_space_of;
template<class T> inline constexpr memory_space memory_space_of_v = memory_space_of<T>::value;

class temporary_storage_ref {
public:
    constexpr temporary_storage_ref() noexcept;
    constexpr temporary_storage_ref(void* data, asc::std::size_t size, memory_space space) noexcept;
    constexpr void* data() const noexcept;
    constexpr asc::std::size_t size_bytes() const noexcept;
    constexpr memory_space space() const noexcept;
    constexpr bool empty() const noexcept;
};

template <class Integer,
    asc::std::enable_if_t<
        asc::std::is_integral_v<Integer> && !asc::std::is_same_v<Integer, bool> && sizeof(Integer) <= 8, int> = 0>
constexpr bool is_aligned(Integer value, Integer alignment) noexcept;
template <class T, asc::std::enable_if_t<!asc::std::is_function_v<T>, int> = 0>
constexpr bool is_aligned(T* pointer, asc::std::size_t alignment) noexcept;

template <class T>
__aicore__ bool is_gm_address(T* pointer) noexcept;
__aicore__ bool is_ub_address(const void* pointer) noexcept;
template <memory_space Space, class T,
    asc::std::enable_if_t<Space == memory_space::global || Space == memory_space::unified_buffer, int> = 0>
__aicore__ T* pointer_from_address(asc::std::uintptr_t address) noexcept;
template <memory_space Space, class T,
    asc::std::enable_if_t<Space == memory_space::global || Space == memory_space::unified_buffer, int> = 0>
__aicore__ asc::std::uintptr_t space_address(T* pointer) noexcept;
}  // namespace asc
```

## Constraints

To reconstruct a pointer, use the same space that produced its integer address. is_aligned returns false for zero alignment. Its integral overload requires the same integer type for both arguments.

## Example

Launch 32 threads per block. The source and destination arrays must be disjoint and the destination must include room for the offset.

```cpp
#include <asc/memory>
#include <simt_api/asc_simt.h>

__global__ void copy_at_offset(const unsigned* src, unsigned* dst, unsigned offset, unsigned count)
{
    using space = asc::memory_space;
    const unsigned i = blockIdx.x * 32 + threadIdx.x;
    if (i < count) {
        const auto base = asc::space_address<space::global>(dst);
        auto* output = asc::pointer_from_address<space::global, unsigned>(
            base + static_cast<asc::std::uintptr_t>(offset) * sizeof(unsigned));
        output[i] = src[i];
    }
}
```

For offset 2 and count 3, dst[2..4] contains src[0..2].

## Related APIs

- [Device interface list](../device_apis.md)

## Individual API reference

- [`is_aligned`](api/is_aligned.md)
- [`is_gm_address`](api/is_gm_address.md)
- [`is_ub_address`](api/is_ub_address.md)
- [`memory_space`](../memory_space.md)
- [`memory_space_of`](../memory_space_of.md)
- [`memory_space_of_v`](../memory_space_of_v.md)
- [`pointer_from_address`](api/pointer_from_address.md)
- [`space_address`](api/space_address.md)
- [`temporary_storage_ref`](../temporary_storage_ref.md)
