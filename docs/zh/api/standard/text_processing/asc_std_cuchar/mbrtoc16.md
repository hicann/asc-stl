# asc::std::mbrtoc16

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

包含公开头文件`<asc/std/cuchar>`，通过`asc::std::mbrtoc16`将多字节输入转换为一个UTF编码单元。Host使用系统转换接口；Device只处理ASCII及空字符。

Host语义参考：[cppreference字符转换接口](https://en.cppreference.com/w/cpp/header/cuchar)。

## 函数原型

以下是设备侧声明。Host 端使用系统的 `std::mbrtoc16`。

```cpp
namespace asc::std {
size_t mbrtoc16(char16_t* output, const char* input, size_t count, mbstate_t* state) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `output` | 输出 | 非空时指向一个可写的char16_t元素；为空时仅计算转换结果。 |
| `input` | 输入 | 输入字节序列。Device非空且count非零时只读取首字节；为空时执行重置路径。 |
| `count` | 输入 | 输入可读取的最大字节数，单位为字节。Device在input非空且count为0时返回`size_t(-2)`。 |
| `state` | 输入/输出 | Host保留跨调用转换状态。Device只在input为空时把非空state重置为初始值，其余路径不更新。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `asc::std::size_t` | Host：正常返回消费字节数，空字符返回0，非法序列返回`size_t(-1)`，输入不足返回`size_t(-2)`；从保存状态输出后续编码单元时，适用的接口可返回`size_t(-3)`。Device：input为空或首字节为空字符时返回0；有效非空ASCII返回1；超出ASCII返回`size_t(-1)`；input非空且count为0返回`size_t(-2)`。 |

## 约束说明

- Device仅支持ASCII和空字符，不保存不完整的多字节输入。input为空时，会把非空output写为空字符，并重置非空state；不要假定这一行为与所有Host系统相同。
- 设备端通过返回值报告编码错误，出错时不设置 `errno`。

## 调用示例

### SIMT · 为词表构造 UTF-16 标签

每个词条有一个独立字节。合法 ASCII 转为相同数值的 UTF-16 码元，非法输入保留替代字符。`[0x41, 0x80, 0]` 得到 `[0x0041, 0xfffd, 0]`。使用一维网格覆盖 `count` 条记录，输入与各输出缓冲区独立。

```cpp
#include <asc/std/cuchar>
#include <asc/std/cstddef>

__global__ void widen_vocab_tags(const char* bytes, char16_t* tags, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char16_t tag = u'\ufffd';
    asc::std::mbrtoc16(&tag, bytes + i, 1, nullptr);
    tags[i] = tag;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cuchar.md)
