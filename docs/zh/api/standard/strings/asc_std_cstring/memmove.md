# asc::std::memmove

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

`asc::std::memmove`在允许重叠的内存区之间复制指定字节数。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
void* memmove(void* destination, const void* source, size_t count) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输出 | 可写的 void* 首地址，从此处开始至少容纳 count 个字节。 |
| `source` | 输入 | 可读的 const void* 首地址，从此处开始至少有 count 个字节可读。 |
| `count` | 输入 | 操作的字节数；不随源对象或目标对象的类型大小自动换算。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `void *` | 返回目标缓冲区的起始指针。 |

## 约束说明

- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 允许源与目标范围重叠，两个范围均须容纳count字节。

## 调用示例

`out` 指向能容纳 9 个 `int` 的全局内存。一个 4 字节数组同时包含源和目标。先把前三个字节右移一位，返回目标 b+1；再左移一位。两次区域都有重叠，每次复制的都是该次调用开始时的原始字节。长度为零时原样返回目标地址；将同一区域移动到自身也保留内容。预期写入 `[1, 1, 2, 3, 1, 2, 3, 1, 1]`。

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_memmove(__gm__ int* out)
{
    unsigned char b[] = {1, 2, 3, 4};
    void* shifted = s::memmove(b + 1, b, 3);
    out[0] = shifted == b + 1;
    out[1] = b[1]; out[2] = b[2]; out[3] = b[3];
    s::memmove(b, b + 1, 3);
    out[4] = b[0]; out[5] = b[1]; out[6] = b[2];
    void* untouched = s::memmove(b, b + 1, 0);
    out[7] = untouched == b && b[0] == 1;
    out[8] = s::memmove(b, b, sizeof(b)) == b && b[3] == 3;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
