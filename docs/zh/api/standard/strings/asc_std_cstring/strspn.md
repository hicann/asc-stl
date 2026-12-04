# asc::std::strspn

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

`asc::std::strspn`统计起始位置连续属于给定字符集合的长度。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
[[nodiscard]] constexpr size_t strspn(const char* value, const char* accepted) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 被统计的窄字符串首地址，以空字符结尾。 |
| `accepted` | 输入 | 接受字符集合，以空字符结尾的窄字符串；起始连续字符须属于该集合方计入长度。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `size_t` | 从 `value` 开头连续属于 `accepted`的字符个数。 |

## 约束说明

- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- value 和 accepted 均为零终止字符串。返回值是从 value 起点连续出现在 accepted 中的字符数；重复的集合成员只表示同一个可接受字符。

## 调用示例

`out` 指向能容纳 3 个 `int` 的全局内存。两个参数均为以零结尾的 const char*。前两个字符 a 和 b 在允许集合中，第三个字符 3 不在。允许集合为空时无法匹配首字符。空输入的前缀长度为 0。预期写入 `[2, 0, 0]`。

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_strspn(__gm__ int* out)
{
    const char text[] = {'a', 'b', '3', 'a', '\0'};
    const char set[] = {'b', 'a', '\0'};
    const char empty[] = {'\0'};
    out[0] = static_cast<int>(s::strspn(text, set));
    out[1] = static_cast<int>(s::strspn(text, empty));
    out[2] = static_cast<int>(s::strspn(empty, set));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
