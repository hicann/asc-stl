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

### SIMT 编程：检查诊断记录的字段范围

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。为目标端诊断记录转换 64 位整数字段。每个线程根据目标的三对上下界输出可表示性位掩码，位 0、1、2 分别对应 `sig_atomic_t`、`wchar_t`、`wint_t`。950PR 上三组边界都能放进 `int64_t`。输入 `[-1,0,2147483647,4294967295,4294967296]` 时输出 `[3,7,7,4,0]`。示例仅检查字段范围；字符编码、输入结束标记和信号处理各有独立语义。

```cpp
#include <asc/std/cstdint>

__global__ void mark_exportable_fields(const asc::std::int64_t* values, asc::std::uint8_t* fields, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto value = values[i];
    const bool status = value >= SIG_ATOMIC_MIN && value <= SIG_ATOMIC_MAX;
    const bool wide_char = value >= WCHAR_MIN && value <= WCHAR_MAX;
    const bool wide_io = value >= static_cast<asc::std::int64_t>(WINT_MIN)
                      && value <= static_cast<asc::std::int64_t>(WINT_MAX);
    fields[i] = static_cast<asc::std::uint8_t>(status | (wide_char << 1) | (wide_io << 2));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
