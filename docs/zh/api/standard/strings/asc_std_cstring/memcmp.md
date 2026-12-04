# asc::std::memcmp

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

`asc::std::memcmp`按字节比较两个内存区。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
[[nodiscard]] int memcmp(const void* left, const void* right, size_t count) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 参与比较的左侧字节缓冲区首地址；可读范围至少包含count个字节。 |
| `right` | 输入 | 参与比较的右侧字节缓冲区首地址；可读范围至少包含count个字节。 |
| `count` | 输入 | 参与比较的字节数；两个缓冲区均须至少可读该长度。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `int` | 返回小于零、等于零或大于零的比较结果，分别表示左侧序列小于、等于或大于右侧序列。 |

## 约束说明

- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 将两个范围中的字节都当作 unsigned char 比较；可以比较相同或重叠的可读范围。首个差异决定结果的正负，count 为零则相等。

## 调用示例

`out` 指向能容纳 4 个 `int` 的全局内存。两个 const void* 指向按无符号字节解释的输入。开头相同，第二个字节 0x80 大于 0x7f。非相等结果只取其符号；只看首字节或比较零个字节均返回 0。预期写入 `[1, 1, 0, 0]`。

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_memcmp(__gm__ int* out)
{
    const unsigned char a[] = {0, 0x80};
    const unsigned char b[] = {0, 0x7f};
    out[0] = s::memcmp(a, b, 2) > 0;
    out[1] = s::memcmp(b, a, 2) < 0;
    out[2] = s::memcmp(a, b, 1);
    out[3] = s::memcmp(a, b, 0);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
