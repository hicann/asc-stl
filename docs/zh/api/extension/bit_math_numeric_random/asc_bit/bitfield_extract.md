# asc::bitfield_extract

## 产品支持情况

<!-- npu="950" id1 -->
- Ascend 950PR&950DT系列产品：支持
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3系列产品：不支持
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2系列产品：不支持
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2推理产品：不支持
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas推理系列产品AI Core：不支持
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas推理系列产品Vector Core：不支持
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas训练系列产品：不支持
<!-- end id7 -->

## 功能说明

头文件为 `<asc/bit>`。

从 `value` 的第 `start` 位起取出连续 `width` 位，将取出的最低位放在结果的第 0 位。

## 函数原型

```cpp
namespace asc {
template <class T>
constexpr T bitfield_extract(T value, int start, int width) noexcept;
}  // namespace asc
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 与 `asc::std::uint32_t` 或 `asc::std::uint64_t` 相同的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待提取位域的无符号整数值。 |
| `start` | 输入 | 位域在`value`中的起始位编号（最低位为第0位）。 |
| `width` | 输入 | 待提取的连续位数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T` | 返回从指定起始位提取并右对齐的位域值。 |

## 约束说明

支持 `asc::std::uint32_t` 和 `asc::std::uint64_t`（包括它们的类型别名）。 位号从最低位 0 开始。设 W 为该类型的位数。

非空位域须满足 `0 <= start && start < W && 0 < width && width <= W - start`。位数为 0 或范围越界时，返回 0。取全部 W 位时返回原值。

## 调用示例

```cpp
#include <asc/bit>
#include <asc/std/cstdint>

using u32 = asc::std::uint32_t;
constexpr auto field = asc::bitfield_extract(u32{0xA5A50AB0}, 4, 8);
static_assert(field == u32{0xAB});
static_assert(asc::bitfield_extract(u32{1}, 32, 0) == u32{0});

bool verify_example()
{
    return asc::bitfield_extract(u32{0xFFFFFFFF}, 31, 2) == u32{0};
}
```

## 关联API

- [本头文件的接口列表](asc_bit.md)
