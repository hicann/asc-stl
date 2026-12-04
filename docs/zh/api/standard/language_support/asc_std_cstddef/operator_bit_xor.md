# asc::std::operator^（byte重载）（函数）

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

头文件路径为：`<asc/std/cstddef>`。

仅在两个操作数相应位不同时置 1，返回新的 asc::std::byte。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 函数原型

```cpp
namespace asc::std {
constexpr byte operator^(byte lhs, byte rhs) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `lhs` | 输入 | 左操作数，类型为 `byte`。 |
| `rhs` | 输入 | 右操作数，类型为 `byte`。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `byte` | 仅在两个操作数相应位不同时置 1。 |

## 约束说明

操作数使用 asc::std::byte；要按整数读取结果，可使用 to_integer。

## 调用示例

由一个 AI Core 将结果写入 `out`，输出缓冲区至少容纳 2 个 `int`。两个操作数的类型都是 byte。结果 0xc3 表示仅一者置位的位。运算返回新的 byte，原值仍为 240。预期依次写入 `[195, 240]`。

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_operator_bit_xor(__gm__ int* out)
{
    s::byte value{0xf0};
    const s::byte mask{0x33};
    const s::byte result = (value ^ mask);
    out[0] = s::to_integer<int>(result);
    out[1] = s::to_integer<int>(value);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
