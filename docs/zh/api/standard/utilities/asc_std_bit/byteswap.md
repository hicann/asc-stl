# asc::std::byteswap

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

头文件路径为：`<asc/std/bit>`。

`asc::std::byteswap`按字节逆序重排整数的对象表示。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 函数原型

```cpp
namespace asc::std {
template<class Integer> [[nodiscard]] constexpr Integer byteswap(Integer value) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Integer` | 整数类型（有符号或无符号均可）。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按字节逆序重排的整数值；仅重排对象表示的字节顺序，不改变各位数值。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `Integer` | 返回各字节逆序后的整数值。 |

## 约束说明

Integer 可以是有符号或无符号整数，不能是 bool。函数按字节反转，与机器采用大端还是小端无关；一个字节的输入保持原值。

## 调用示例

由一个 AI Core 将结果写入 `out`，输出缓冲区至少容纳 5 个 `int`。950 上 unsigned short 占两个字节，交换后 0x1234 变为 0x3412。unsigned char 只有一个字节，值保持不变。后续分别反转 32 位和 64 位无符号整数的全部字节，再用有符号 short 检查同一个 16 位模式。预期依次写入 `[1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_byteswap(__gm__ int* out)
{
    out[0] = s::byteswap(static_cast<unsigned short>(0x1234)) == 0x3412;
    out[1] = s::byteswap(static_cast<unsigned char>(0xa5)) == 0xa5;
    out[2] = s::byteswap(0x01020304u) == 0x04030201u;
    out[3] = s::byteswap(0x0102030405060708ULL) == 0x0807060504030201ULL;
    out[4] = s::byteswap(static_cast<short>(0x1234)) == 0x3412;
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)
