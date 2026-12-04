# MB_LEN_MAX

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

头文件为 `<asc/std/climits>`。

`MB_LEN_MAX` 给出实现支持的所有语言环境中，一个多字节字符最多占用的字节数。它是整型常量，可用于声明固定长度数组。

## 声明

直接使用 `MB_LEN_MAX`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

字符串结尾的空字符另占一个字节。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。用该宏分配容纳单个多字节字符的缓冲区。第一个元素写入缓冲区的字节数，第二个检查缓冲区至少容纳一个字节。若还需字符串终止符，应另留一个字节。950PR 上预期依次写入 `[16, 1]`。

```cpp
#include <asc/std/climits>

extern "C" __global__ __vector__ void example_climits_mb_len_max(__gm__ int* out)
{
    char character[MB_LEN_MAX];
    out[0] = static_cast<int>(sizeof(character));
    out[1] = sizeof(character) >= 1;
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
