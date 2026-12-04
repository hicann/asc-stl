# `asc::std::operator<<`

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

将 `lhs` 的各位向左移动 `shift` 位，空出的位置补 0。结果以新的 `byte` 返回。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 函数原型

```cpp
namespace asc::std {
template<class Integer> constexpr byte operator<<(byte lhs, Integer shift) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Integer` | 移位位数的整数类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `lhs` | 输入 | 左操作数，类型为 `byte`。 |
| `shift` | 输入 | 左移的位数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `byte` | 返回`lhs`的整数值左移`shift`位后得到的`byte`值。 |

## 约束说明

位移量必须是整数，且在 [0, unsigned int 的位宽) 范围内。运算先将 byte 转为 unsigned int，再把结果转换回 byte。

## 调用示例

由一个 AI Core 将结果写入 `out`，输出缓冲区至少容纳 4 个 `int`。左操作数为 byte，移位数为 int。结果 0xc0 表示左移两位后保留的低八位。运算返回新的 byte，原值仍为 240。另以 unsigned int 传入位移量 0、8。0 保留 129；8 在 unsigned int 的有效位宽内，转换回一个 8 位字节后结果为 0。预期依次写入 `[192, 240, 129, 0]`。

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_operator_shift_left(__gm__ int* out)
{
    s::byte value{0xf0};
    const s::byte result = (value << 2);
    out[0] = s::to_integer<int>(result);
    out[1] = s::to_integer<int>(value);
    s::byte edge{0x81};
    out[2] = s::to_integer<int>(edge << 0u);
    out[3] = s::to_integer<int>(edge << 8u);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
