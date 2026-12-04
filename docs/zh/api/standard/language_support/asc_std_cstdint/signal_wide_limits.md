# 信号整数与宽字符整数范围宏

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

头文件为 `<asc/std/cstdint>`。

这三对宏分别给出 sig_atomic_t、wchar_t 和 wint_t 的边界。wchar_t 表示宽字符单元，wint_t 用于接受宽字符值和宽字符输入输出的结束标记。

## 声明

六个名称都是不带参数的整型常量宏。读取它们无需注册信号处理函数或执行输入输出。

`SIG_ATOMIC_MIN`, `SIG_ATOMIC_MAX`, `WCHAR_MIN`, `WCHAR_MAX`, `WINT_MIN`, `WINT_MAX`

## 约束说明

以目标编译器的整数模型解释这些值。宏的存在仅说明相应的类型边界，设备运行时是否支持信号或输入输出属于另外的接口。

## 调用示例

`out` 指向能容纳 6 个 `int` 的全局内存。在 950PR 上， sig_atomic_t 边界为 −2147483648 和 2147483647，wint_t 的边界为 0 和 4294967295。中间两项使用 wchar_t 自身的 numeric_limits。六个比较均为真。预期输出 `[1, 1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/cstdint>
#include <asc/std/limits>

extern "C" __global__ __vector__ void example_cstdint_signal_wide_limits(__gm__ int* out)
{
    out[0] = SIG_ATOMIC_MIN == (-2147483647 - 1);
    out[1] = SIG_ATOMIC_MAX == 2147483647;
    out[2] = WCHAR_MIN == asc::std::numeric_limits<wchar_t>::lowest();
    out[3] = WCHAR_MAX == asc::std::numeric_limits<wchar_t>::max();
    out[4] = WINT_MIN == 0;
    out[5] = WINT_MAX == 4294967295U;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
