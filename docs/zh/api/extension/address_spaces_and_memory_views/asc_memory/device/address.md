# 地址空间、对齐与临时存储

## 产品支持情况

- Ascend 950PR、950DT 系列。

## 功能说明

头文件为 `<asc/memory>`。在 AIV 控制段可从标准 `span` 元素类型上的 `__gm__` 或 `__ubuf__` 限定判断内存位置。在纯 SIMT 中对通用指针使用 is_gm_address 或 is_ub_address。is_aligned 检查对齐；space_address 和 pointer_from_address 在 SIMT 中往返转换 GM、UB 地址。temporary_storage_ref 为已有内存附加字节数和地址空间。

## 接口原型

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

## 参数说明

| 参数 | 说明 |
| --- | --- |
| value、pointer、alignment | 整数、待检查的指针和对齐字节数。 |
| Space、T、address | 转换前后的地址空间标签、指向的类型和该空间内的整数地址。 |
| data、size、space | 临时存储起始地址、字节数和所属空间。 |

## 返回值说明

地址判断返回 bool；space_address 返回整数地址，pointer_from_address 返回对应指针。

## 约束说明

还原指针时，地址空间须与取出整数地址时一致。`is_aligned` 的对齐值为 0 时返回 `false`。整数重载的两个参数须为同一整数类型。

## 调用示例

下面的 SIMT 核函数把一段 GM 数据写到输出缓冲区指定的元素偏移。调用方保证两个缓冲区互不重叠，且输出有足够空间；每块启动 32 个线程。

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

传入偏移 2 和元素数 3 后，`dst[2..4]` 分别得到 `src[0..2]` 的值。

## 关联API

- [本头文件的接口列表](../device_apis.md)

## 逐项 API 参考

- [`is_aligned`](api/is_aligned.md)
- [`is_gm_address`](api/is_gm_address.md)
- [`is_ub_address`](api/is_ub_address.md)
- [`memory_space`](../memory_space.md)
- [`memory_space_of`](../memory_space_of.md)
- [`memory_space_of_v`](../memory_space_of_v.md)
- [`pointer_from_address`](api/pointer_from_address.md)
- [`space_address`](api/space_address.md)
- [`temporary_storage_ref`](../temporary_storage_ref.md)
