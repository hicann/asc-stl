# asc::std::memset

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

`asc::std::memset`把指定数量的字节写成同一个字节值。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
void* memset(void* destination, int value, size_t count) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输出 | 可写的 void* 首地址，从此处开始至少容纳 count 个字节。 |
| `value` | 输入 | 写入每个字节的字节值；转换为unsigned char后写入。 |
| `count` | 输入 | 操作的字节数；不随源对象或目标对象的类型大小自动换算。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `void *` | 返回目标缓冲区的起始指针。 |

## 约束说明

- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 目标范围须可写且容纳count字节；value先转换为unsigned char后逐字节写入。

## 调用示例

`out` 指向能容纳 5 个 `int` 的全局内存。填充值的参数是 int。0x105 转为 8 位无符号字节后为 5，仅写入数组中间的两个字节。长度为零的第二次调用不写入。预期写入 `[1, 7, 5, 5, 10]`。

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_memset(__gm__ int* out)
{
    unsigned char bytes[] = {7, 8, 9, 10};
    void* start = s::memset(bytes + 1, 0x105, 2);
    s::memset(bytes, 0, 0);
    out[0] = start == bytes + 1;
    for (int i = 0; i < 4; ++i) {
        out[i + 1] = bytes[i];
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
