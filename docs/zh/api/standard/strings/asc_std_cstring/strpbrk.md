# asc::std::strpbrk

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

`asc::std::strpbrk`查找首次属于给定字符集合的字符位置。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
[[nodiscard]] constexpr const char* strpbrk(const char* value, const char* accepted) noexcept;
}
```

```cpp
namespace asc::std {
[[nodiscard]] constexpr char* strpbrk(char* value, const char* accepted) noexcept;
}
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | `const char*`。以空字符结尾的字符串首地址。 |
| `accepted` | 输入 | 接受字符集合，以空字符结尾的窄字符串；命中其中任一字符即为查找成功。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | `char*`。以空字符结尾的字符串首地址。 |
| `accepted` | 输入 | 接受字符集合，以空字符结尾的窄字符串；命中其中任一字符即为查找成功。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `const char *` | 返回匹配位置的指针；没有匹配项时返回空指针。 |
| 原型2 | `char *` | 返回匹配位置的指针；没有匹配项时返回空指针。 |

## 约束说明

- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 查找不会改写原字符串。匹配时返回的指针指向原字符串，须在该字符串仍有效时使用。

## 调用示例

`out` 指向能容纳 3 个 `int` 的全局内存。在源字符串里找第一个属于给定集合的字符。集合中 c 写在 b 前面，但输入中 b 先出现。两个重载保留输入的可写性；空集合没有匹配项。预期写入 `[1, 1, 1]`。

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strpbrk(__gm__ int* out)
{
    char text[] = {'a', 'b', 'c', '\0'};
    const char* read = text;
    const char any[] = {'c', 'b', '\0'};
    const char empty[] = {'\0'};
    char* p = s::strpbrk(text, any);
    const char* q = s::strpbrk(read, any);
    out[0] = p == text + 1;
    out[1] = q == read + 1;
    out[2] = s::strpbrk(read, empty) == nullptr;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
