# asc::bit_reverse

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

将 32 位或 64 位无符号整数的所有位按相反顺序排列。最低位变为最高位，最高位变为最低位。

## 函数原型

```cpp
namespace asc {
template <class T>
constexpr T bit_reverse(T value) noexcept;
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
| `value` | 输入 | 待反转全部二进制位的无符号整数值。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T` | 返回所有二进制位逆序排列后的整数。 |

## 约束说明

支持 `asc::std::uint32_t` 和 `asc::std::uint64_t`（包括它们的类型别名）。 设位宽为 W，输入的第 i 位成为结果的第 W − 1 − i 位。

## 调用示例

```cpp
#include <asc/bit>
#include <asc/std/cstdint>

using u32 = asc::std::uint32_t;
using u64 = asc::std::uint64_t;
static_assert(asc::bit_reverse(u32{0x0000000D}) == u32{0xB0000000});

bool verify_example()
{
    return asc::bit_reverse(u64{1}) == u64{0x8000000000000000};
}
```

## 关联API

- [本头文件的接口列表](asc_bit.md)
