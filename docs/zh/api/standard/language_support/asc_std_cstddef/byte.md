# asc::std::byte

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

头文件路径为：`<asc/std/cstddef>`。

`asc::std::byte`定义不带算术含义的单字节值类型。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 声明

```cpp
namespace asc::std {
enum class byte : unsigned char {};
}
```

## 约束说明

byte 是以 unsigned char 为底层类型的枚举。可按位操作；需要整数值时显式使用 to_integer。

## 调用示例

由一个 AI Core 将结果写入 `out`，输出缓冲区至少容纳 2 个 `int`。用花括号把 0x21 放入一个 byte。读成 int 是 33，此对象占一个字节。预期依次写入 `[33, 1]`。

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_byte(__gm__ int* out)
{
    s::byte flags{0x21};
    out[0] = s::to_integer<int>(flags);
    out[1] = sizeof(flags);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
