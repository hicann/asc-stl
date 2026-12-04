# CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED` 可以判断当前配置能否判断表达式是否正在常量求值。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

编译器支持可靠的常量求值检测时为 1。值为 0 时，不能依赖回退实现区分编译时与运行时。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。本例的 BiSheng 提供常量求值检测，能力宏为 1。constexpr 的 bool 初始化在编译时发生；给全局内存元素赋值时的普通调用属于运行时上下文，两个结果分别为真和假。预期写入 `[1, 0]`。

```cpp
#include <asc/std/version>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_is_constant_evaluated(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED
    constexpr bool at_compile_time = s::is_constant_evaluated();
    out[0] = at_compile_time;
    out[1] = s::is_constant_evaluated();
    #else
    out[0] = -1;
    out[1] = -1;
    #endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
