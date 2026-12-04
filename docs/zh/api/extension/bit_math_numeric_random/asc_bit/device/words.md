# 字节重排与双字移位

## 产品支持情况

- Ascend 950PR、950DT 系列。

## 功能说明

头文件为 `<asc/bit>`。byte_permute 从两个输入字中选择字节。双字移位把高、低两个 32 位整数拼接后移位，取其中的 32 位。

## 函数原型

```cpp
namespace asc {
asc::std::uint32_t byte_permute(
    asc::std::uint32_t x, asc::std::uint32_t y, asc::std::uint32_t selector) noexcept;
asc::std::uint32_t funnel_shift_left(
    asc::std::uint32_t lo, asc::std::uint32_t hi, unsigned shift, bool clamp) noexcept;
asc::std::uint32_t funnel_shift_right(
    asc::std::uint32_t lo, asc::std::uint32_t hi, unsigned shift, bool clamp) noexcept;
}  // namespace asc
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| x、y、selector | `x` 和 `y` 是两个 32 位输入。`selector` 指定每个输出字节的来源。 |
| lo、hi、shift | 低 32 位、高 32 位和移位量。 |
| clamp | true 时最多移 32 位；false 时移位量对 32 取模。 |

## 返回值说明

返回一个 32 位无符号整数。

## 约束说明

在 SIMT 线程中调用。左移 0 位取 hi，右移 0 位取 lo。

## 调用示例

让一个线程把字节重排和两种移位方式的结果写到三个位置。

```cpp
#include <asc/bit>

__global__ void select_words(unsigned* out)
{
    if (threadIdx.x != 0) return;
    out[0] = asc::byte_permute(0x44332211u, 0x88776655u, 0x3210u); // 0x44332211
    out[1] = asc::funnel_shift_left(7, 9, 32, true);                // 7
    out[2] = asc::funnel_shift_right(7, 9, 32, false);              // 7
}
```

**预期结果**　用 1 个块、1 个线程启动，out 的前三个数依次为 0x44332211、7、7。

## 关联API

- [本头文件的接口列表](../device_apis.md)
