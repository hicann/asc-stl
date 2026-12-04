# EILSEQ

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

包含 `<asc/std/cerrno>` 后，Kernel 可以用错误码 `EILSEQ` 报告以下情况：字符转换遇到无效的字节序列。

## 声明

设备编译时，头文件提供如下固定值。Host 从平台 C 库取得同名宏。

```cpp
#define EILSEQ 84
```

## 约束说明

设备将 `EILSEQ` 定义为正的 int 常量 84。如果编译前已将该宏定义为其他值，此头会报编译错误。Kernel 可把该常量写入调用方的状态槽；读取宏本身不会产生错误或改变状态。Host 上按平台的 `<cerrno>` 解释错误码。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。只检查这两个输入字节。0x41 是合法的单字节 UTF-8 字符，0xff 不能出现在合法 UTF-8 序列中，示例主动报告 EILSEQ。预期写入 `[0, 84]`。

```cpp
#include <asc/std/cerrno>

extern "C" __global__ __vector__ void example_cerrno_eilseq(__gm__ int* out)
{
    unsigned char first[] = {0x41, 0xff};
    for (int i = 0; i < 2; ++i) {
        out[i] = first[i] == 0xff ? EILSEQ : 0;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cerrno.md)
