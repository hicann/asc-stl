# asc::std::tolower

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

头文件路径为：`<asc/std/cctype>`。

`asc::std::tolower`将大写字母转换为对应小写字母；无对应转换时返回原值。

标准语义参考：[cppreference `cctype`](https://en.cppreference.com/w/cpp/header/cctype)。

## 函数原型

```cpp
namespace asc::std {
int tolower(int value) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 传入一个 `int`，其值为字节的无符号编码或输入结束标记 `EOF`。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `int` | 将 A–Z 映射到 a–z；设备对其他输入保留原值，包括 EOF。 |

## 约束说明

传入 int 值。跨环境可用的输入是 EOF 或可用 unsigned char 表示的值。若输入来自可能带符号的 char，先转成 unsigned char，再提升为 int；由读入函数返回的 EOF 应原样传递。设备使用固定 C 规则；Host 委托给标准库并遵循它的字符分类规则。

## 调用示例

单核调用时，`out` 至少容纳 6 个 `int`。参数与返回值的类型均为 int。将 A、Z 转为 a、z，已经是小写的 a 保持原值。数字字符 7 保持编码 55。最后两项分别传入字节 0xff 提升得到的 255 和输入结束标记 EOF。255 保持原值；EOF 仍返回 EOF。预期写入 `[97, 122, 97, 55, 255, 1]`。

```cpp
#include <asc/std/cctype>
#include <stdio.h>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cctype_tolower(__gm__ int* out)
{
    out[0] = static_cast<int>(s::tolower('A'));
    out[1] = static_cast<int>(s::tolower('Z'));
    out[2] = static_cast<int>(s::tolower('a'));
    out[3] = static_cast<int>(s::tolower('7'));
    const int high_byte = static_cast<unsigned char>(0xff);
    out[4] = s::tolower(high_byte);
    out[5] = s::tolower(EOF) == EOF;
}
```


## 关联API

- [本头文件的接口列表](asc_std_cctype.md)
