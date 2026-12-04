# asc::std::mbrtoc8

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

包含公开头文件`<asc/std/cuchar>`，通过`asc::std::mbrtoc8`将多字节输入转换为一个UTF编码单元。Host使用系统转换接口；Device只处理ASCII及空字符。该接口要求C++20。

Host语义参考：[cppreference字符转换接口](https://en.cppreference.com/w/cpp/header/cuchar)。

## 函数原型

以下是设备侧声明。Host 端使用系统的 `std::mbrtoc8`。

```cpp
namespace asc::std {
size_t mbrtoc8(char8_t* output, const char* input, size_t count, mbstate_t* state) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `output` | 输出 | 非空时指向一个可写的char8_t元素；为空时仅计算转换结果。 |
| `input` | 输入 | 输入字节序列。Device非空且count非零时只读取首字节；为空时执行重置路径。 |
| `count` | 输入 | 输入可读取的最大字节数，单位为字节。Device在input非空且count为0时返回`size_t(-2)`。 |
| `state` | 输入/输出 | Host保留跨调用转换状态。Device只在input为空时把非空state重置为初始值，其余路径不更新。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `asc::std::size_t` | Host：正常返回消费字节数，空字符返回0，非法序列返回`size_t(-1)`，输入不足返回`size_t(-2)`；从保存状态输出后续编码单元时，适用的接口可返回`size_t(-3)`。Device：input为空或首字节为空字符时返回0；有效非空ASCII返回1；超出ASCII返回`size_t(-1)`；input非空且count为0返回`size_t(-2)`。 |

## 约束说明

- 使用 C++20 的 `char8_t`。Host 端的系统库也必须提供此转换函数。

- Device仅支持ASCII和空字符，不保存不完整的多字节输入。input为空时，会把非空output写为空字符，并重置非空state；不要假定这一行为与所有Host系统相同。
- 设备端通过返回值报告编码错误，出错时不设置 `errno`。

## 调用示例

`out` 指向能容纳 9 个 `int` 的全局内存。输入指针指向 char 数组，count 是可读字节数，输出指针指向 char8_t。在设备固定 C 区域设置下，读取 A 消耗 1 个字节，码元值为 65。count 为 0 表示输入不足，返回 size_t(-2)；读到 0x80 表示无效输入，返回 size_t(-1)。这两次都保留原来的 65。读取结尾的零字节则返回 0，并把码元写成 0。最后两项检查空输出指针仅计算消耗量，以及空输入指针即使 count 为 4 仍走复位路径。两种设备调用均允许状态指针为空。预期写入 `[1, 65, 1, 1, 65, 0, 0, 1, 1]`。

```cpp
#include <asc/std/cuchar>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cuchar_mbrtoc8(__gm__ int* out)
{
    s::mbstate_t state{};
    const char input[] = {'A', static_cast<char>(0x80), '\0'};
    char8_t unit = u8'?';
    out[0] = static_cast<int>(s::mbrtoc8(&unit, input, 1, &state));
    out[1] = static_cast<int>(unit);
    out[2] = s::mbrtoc8(&unit, input, 0, &state) == static_cast<s::size_t>(-2);
    out[3] = s::mbrtoc8(&unit, input + 1, 1, &state) == static_cast<s::size_t>(-1);
    out[4] = static_cast<int>(unit);
    out[5] = static_cast<int>(s::mbrtoc8(&unit, input + 2, 1, &state));
    out[6] = static_cast<int>(unit);
    out[7] = s::mbrtoc8(nullptr, input, 1, nullptr) == 1;
    out[8] = s::mbrtoc8(&unit, nullptr, 4, nullptr) == 0 && unit == 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cuchar.md)
