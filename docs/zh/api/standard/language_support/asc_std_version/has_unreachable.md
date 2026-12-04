# CANN_ASC_STL_HAS_UNREACHABLE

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_UNREACHABLE` 可以判断当前配置能否用 `unreachable()` 标记程序逻辑保证不会执行的位置。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

本版本在 C++17 和 C++20 下均将该宏定义为 1。

## 调用示例

`out` 指向全局内存，可写入 1 个 `int`。此宏取 1，可以声明永远不会到达的控制流位置。noexcept 只检查这个无参数调用是否承诺不抛异常，表达式不会执行，结果为真。预期写入 `[1]`。

```cpp
#include <asc/std/version>
#include <asc/std/utility>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_unreachable(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_UNREACHABLE
    out[0] = noexcept(s::unreachable());
    #else
    out[0] = -1;
    #endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
