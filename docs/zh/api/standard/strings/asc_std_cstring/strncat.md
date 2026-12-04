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

- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 两个范围不得重叠。`count` 只限制从源串追加的字符数。目标还需要保留原字符串以及一个新的终止空字符。

## 调用示例

`out` 指向能容纳 5 个 `int` 的全局内存。dst 是有五个位置的可写 char 数组，原字符串为 a；src 是只读字符串 bc。上限 1 只追加 b，再写结束符。上限 0 保留现有字符串和其后的哨兵。返回值仍指向 dst 起点。最后从无终止符的两个可读字节追加 x、y。上限正好是 2，目标的最后一格用于终止符。预期写入 `[1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strncat(__gm__ int* out)
{
    char dst[5] = {'a', '\0', '?', '?', '?'};
    const char src[] = {'b', 'c', '\0'};
    char* result = s::strncat(dst, src, 1);
    out[0] = result == dst;
    out[1] = dst[0] == 'a' && dst[1] == 'b';
    out[2] = dst[2] == '\0';
    s::strncat(dst, src, 0);
    out[3] = dst[2] == '\0' && dst[3] == '?';
    const char raw[] = {'x', 'y'};
    s::strncat(dst, raw, 2);
    out[4] = dst[2] == 'x' && dst[3] == 'y' && dst[4] == '\0';
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
