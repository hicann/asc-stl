# 位反转、位域和置位查询

## 产品支持情况

- Ascend 950PR、950DT 系列。

## 功能说明

头文件为 `<asc/bit>`。位号从最低位 0 开始。`bit_reverse` 反转所有位的顺序。`bitmask` 生成连续的 1，`bitfield_extract` 读取这些位置的值，`bitfield_insert` 将新值写入这些位置。`bit_fns` 从低位向高位查找指定序号的 1。

## 函数原型

```cpp
namespace asc {
template<class T> constexpr T bit_reverse(T value) noexcept;
template<class T = asc::std::uint32_t> constexpr T bitmask(int start, int width) noexcept;
template<class T> constexpr T bitfield_extract(T value, int start, int width) noexcept;
template<class T> constexpr T bitfield_insert(T dst, T src, int start, int width) noexcept;
template<class T> constexpr int bit_fns(T mask, int rank) noexcept;
}  // namespace asc
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| T | asc::std::uint32_t 或 asc::std::uint64_t，含同型别名。 |
| start、width | 起始位号和连续位数。 |
| value、dst、src、mask | 待处理的值、写入目标、位域来源和待搜索的位图。 |
| `rank` | 要查找的 1 的序号。`0` 表示最低的一个 1。 |

## 返回值说明

前四个函数返回 `T`。`bit_fns` 返回找到的位号。序号为负或超出 1 的个数时返回 `-1`。

## 约束说明

设 W 为 T 的位数。非空窗口须满足 0 ≤ start < W 且 0 < width ≤ W − start。窗口为空或越界时，掩码与提取返回 0，插入保留目标值。

## 调用示例

一个 SIMT 线程分别处理两种位宽。32 位和 64 位整数 1 反转后，分别只置第 31 和第 63 位。

```cpp
#include <asc/bit>

template<class T>
__aicore__ bool check_word(T one)
{
    const auto mask = asc::bitmask<T>(4, 3);
    const auto word = asc::bitfield_insert(T{0x80}, T{5}, 4, 3);
    return mask == T{0x70} && word == T{0xd0} &&
           asc::bitfield_extract(word, 4, 3) == T{5} &&
           asc::bit_reverse(one) == (one << (sizeof(T) * 8 - 1)) &&
           asc::bit_fns(T{0xa}, 1) == 3;
}

__global__ void bit_fields(unsigned* out)
{
    using U32 = asc::std::uint32_t;
    using U64 = asc::std::uint64_t;
    out[threadIdx.x] = check_word(U32{1}) && check_word(U64{1}) &&
                       asc::bitmask(31, 2) == 0;
}
```

**预期结果**　用 1 个块、1 个线程启动，out[0] 为 1。

## 关联API

- [本头文件的接口列表](../device_apis.md)
