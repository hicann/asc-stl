# asc::std::strncat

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

头文件路径为：`<asc/std/cstring>`。

`asc::std::strncat`最多追加指定数量的窄字符。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
constexpr char* strncat(char* destination, const char* source, size_t count) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输入/输出 | 指向已以空字符结束的可写字符串的 char*。除原字符串内容之外，还需有足够位置容纳实际追加的字符和一个终止符。 |
| `source` | 输入 | 指向可读源字符的 const char*。传入的范围须含终止空字符，或至少有 count 个可读字符。 |
| `count` | 输入 | size_t 类型的字符数量上限。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `char *` | 返回目标缓冲区的起始指针。 |

## 约束说明

- 目标须指向可写的终止字符串。开启库断言时检查目标指针，计数非零时也检查源指针。即使计数为零，也需要有效的目标。
- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 两个范围不得重叠。`count` 只限制从源串追加的字符数。目标还需要保留原字符串以及一个新的终止空字符。

## 调用示例

### SIMT 编程：将定宽字段追加到标签

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。编码名占恰好三个可读字节，可能没有终止符。先将输出槽置为 `"T:"`，追加最多三个字符，再写终止符。六字节输出槽正好容纳最长结果。三个三字节输入字段分别为 `RGB`、`{'Y', '\0', '?'}` 和 `F16`，输出标签分别为 `T:RGB`、`T:Y` 和 `T:F16`。

```cpp
#include <asc/std/cstring>

__global__ void append_codec_field(const char* codecs, char* labels, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto field = codecs + 3 * i;
    auto label = labels + 6 * i;
    asc::std::strcpy(label, "T:");
    asc::std::strncat(label, field, 3);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
