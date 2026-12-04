# CANN_ASC_STL_HAS_FORMAT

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_FORMAT` 可以判断当前配置能否在编译期检查格式字符串。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

C++17 下为 0。C++20 及以上模式中，编译器支持 `consteval`（标准特性宏或毕昇关键字检测）时为 1。`format_to_n_result` 可单独查询。

## 调用示例

`out` 指向全局内存，可写入 1 个 `int`。能力宏由编译器是否可在编译期强制校验格式串决定。C++20 启用该能力时，示例检查单个 int 参数的格式串类型。C++17 走备用分支，仍能使用格式化结果记录类型；两条路径都写入 1。预期写入 `[1]`。

```cpp
#include <asc/std/version>
#include <asc/std/format>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_format(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_FORMAT
    using F = s::format_string<int>;
    out[0] = sizeof(F) > 0;
    #else
    out[0] = !CANN_ASC_STL_HAS_FORMAT && CANN_ASC_STL_HAS_FORMAT_TO_N_RESULT;
    #endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
