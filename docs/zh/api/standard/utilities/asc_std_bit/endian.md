# asc::std::endian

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

`asc::std::endian`列出大端、小端与本机字节序标签。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 声明

```cpp
namespace asc::std {
enum class endian;
} // namespace asc::std
```


| 枚举成员 | 含义 |
| --- | --- |
| `little` | 低位字节位于较低地址。 |
| `big` | 高位字节位于较低地址。 |
| `native` | 当前编译目标的顺序。 |

## 约束说明

- `endian::native`与`endian::little`或`endian::big`之一相等，不支持混合字节序。
- 编译时确定 native 的值。950PR Kernel 使用小端；可移植代码可通过比较枚举成员判断目标的字节顺序。

## 调用示例

由一个 AI Core 将结果写入 `out`，输出缓冲区至少容纳 2 个 `int`。枚举没有函数参数。在 950 小端设备上，多字节整数的低位字节存放在较小地址。native 与 little 相等，little 与 big 不同。预期依次写入 `[1, 0]`。

```cpp
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_endian(__gm__ int* out)
{
    out[0] = s::endian::native == s::endian::little;
    out[1] = s::endian::little == s::endian::big;
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)
