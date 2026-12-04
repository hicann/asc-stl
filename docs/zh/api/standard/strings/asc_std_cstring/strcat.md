# asc::std::strcat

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

`asc::std::strcat`把窄字符串追加到目标字符串末尾。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
constexpr char* strcat(char* destination, const char* source) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输入/输出 | destination进入调用时须已包含终止空字符；容量至少为原目标长度+strlen(source)+1。 |
| `source` | 输入 | 指向可读的零终止源字符串的 const char*。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `char *` | 返回目标缓冲区的起始指针。 |

## 约束说明

- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 两个字符串不得重叠。`destination` 至少能容纳两个原字符串的字符数之和再加一个终止空字符。

## 调用示例

`out` 指向能容纳 4 个 `int` 的全局内存。dst 是有五个位置的可写 char 数组，原字符串为 a；src 是只读字符串 bc。追加后得到 abc 及结束符，额外的第五个位置保持原值。返回值仍指向 dst 起点。预期写入 `[1, 1, 1, 1]`。

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strcat(__gm__ int* out)
{
    char dst[5] = {'a', '\0', '?', '?', '?'};
    const char src[] = {'b', 'c', '\0'};
    char* result = s::strcat(dst, src);
    out[0] = result == dst;
    out[1] = dst[0] == 'a' && dst[1] == 'b';
    out[2] = dst[2] == 'c' && dst[3] == '\0';
    out[3] = dst[4] == '?';
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
