# CANN_ASC_STL_HAS_NATIVE_CONCEPTS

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_NATIVE_CONCEPTS` 可以判断当前配置能否使用 C++ 的 `concept` 语法描述模板参数约束。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

C++17 下为 0。C++20 及以上模式中，编译器定义的 `__cpp_concepts` 至少为 `201907L` 时为 1。C++17 可使用布尔形式的类型判断。

## 调用示例

`out` 指向全局内存，可写入 1 个 `int`。启用原生 concept 语法的 C++20 编译器选第一支；C++17 用第二支的布尔谓词写法。两种形式都判断两个 int 类型相同，所以结果都是 1。预期写入 `[1]`。

```cpp
#include <asc/std/version>
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_native_concepts(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_NATIVE_CONCEPTS
    out[0] = s::same_as<int, int>;
    #else
    out[0] = CANN_ASC_STL_HAS_CONCEPT_PREDICATES && s::same_as<int, int>;
    #endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
