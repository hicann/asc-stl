# CHAR_BIT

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

头文件路径为：`<asc/std/climits>`。

`CHAR_BIT` 给出一个 C++ 字节占用的二进制位数。sizeof(char) 始终等于 1，这里一个字节含 8 位。

标准语义参考：[cppreference `climits`](https://en.cppreference.com/w/cpp/header/climits)。

## 声明

直接使用 `CHAR_BIT`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

`sizeof` 的单位是字节。将 `sizeof(T)` 乘以 `CHAR_BIT` 可得到位数。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。CHAR_BIT 给出一个字节的位数。950 上一个 unsigned char 占 1 字节，含 8 位。预期依次写入 `[8, 1]`。

```cpp
#include <asc/std/climits>

extern "C" __global__ __vector__ void example_char_bit(__gm__ int* out)
{
    out[0] = CHAR_BIT;
    out[1] = sizeof(unsigned char);
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
