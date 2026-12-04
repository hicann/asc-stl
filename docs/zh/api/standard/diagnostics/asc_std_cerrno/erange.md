# ERANGE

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

包含 `<asc/std/cerrno>` 后，Kernel 可以用错误码 `ERANGE` 报告以下情况：数值超出了结果类型可表示的范围。

## 声明

设备编译时，头文件提供如下固定值。Host 从平台 C 库取得同名宏。

```cpp
#define ERANGE 34
```

## 约束说明

设备将 `ERANGE` 定义为正的 int 常量 34。如果编译前已将该宏定义为其他值，此头会报编译错误。Kernel 可把该常量写入调用方的状态槽；读取宏本身不会产生错误或改变状态。Host 上按平台的 `<cerrno>` 解释错误码。

## 调用示例

`out` 指向全局内存，可写入 4 个 `int`。转换为 8 位无符号数前分别检查上下界。−1 和 256 超界，0 和 255 正好位于允许范围的两端。示例通过状态槽显式报告 ERANGE。预期写入 `[34, 0, 0, 34]`。

```cpp
#include <asc/std/cerrno>

extern "C" __global__ __vector__ void example_cerrno_erange(__gm__ int* out)
{
    int samples[] = {-1, 0, 255, 256};
    for (int i = 0; i < 4; ++i) {
        out[i] = (samples[i] < 0 || samples[i] > 255) ? ERANGE : 0;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cerrno.md)
