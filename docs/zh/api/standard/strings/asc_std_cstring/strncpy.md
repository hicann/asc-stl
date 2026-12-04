# asc::std::strncpy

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

`asc::std::strncpy`按指定宽度复制窄字符串并依标准规则填充。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
constexpr char* strncpy(char* destination, const char* source, size_t count);
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输出 | destination须可写且至少容纳count个字符。源较短时补零，源长度达到count时不会追加终止空字符。 |
| `source` | 输入 | 指向可读源字符的 const char*。传入的范围须含终止空字符，或至少有 count 个可读字符。 |
| `count` | 输入 | size_t 类型的字符数量上限。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `char *` | 返回目标缓冲区的起始指针。 |

## 约束说明

- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 两个范围不得重叠。恰好写入 `count` 个字符；若前 `count` 个源字符均非零，目标中不会自动添加终止符。

## 调用示例

`out` 指向能容纳 6 个 `int` 的全局内存。可写目标有五个 char。上限为 1 时只复制 x，没有附加结束符；上限为 4 时复制 xy，并用零补足到四个字符。最后一个位置不在写入范围。长度为零的调用保留目标的首尾字符。预期写入 `[1, 1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strncpy(__gm__ int* out)
{
    const char src[] = {'x', 'y', '\0'};
    char dst[] = {'?', '?', '?', '?', '?'};
    char* result = s::strncpy(dst, src, 1);
    out[0] = result == dst;
    out[1] = dst[0] == 'x' && dst[1] == '?';
    s::strncpy(dst, src, 4);
    out[2] = dst[0] == 'x' && dst[1] == 'y';
    out[3] = dst[2] == '\0' && dst[3] == '\0';
    out[4] = dst[4] == '?';
    s::strncpy(dst, src, 0);
    out[5] = dst[0] == 'x' && dst[4] == '?';
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
