# CANN_ASC_STL_HAS_SOURCE_LOCATION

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_SOURCE_LOCATION` 可以判断当前配置能否用 `source_location::current()` 读取调用位置。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

C++17 和 C++20 中均为 1。950PR 可读取调用行号。若需完整的标准修订（含文件名和函数名），在 Host 上另外判断 `CANN_ASC_STL_LIB_source_location` 是否定义。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。设备上的子集能力宏为 1，current() 可记录调用行。第二项检查完整标准修订宏；该宏在设备端未定义，不能据此承诺文件名和函数名字符串可用。预期写入 `[1, 0]`。

```cpp
#include <asc/std/version>
#include <asc/std/source_location>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_source_location(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_SOURCE_LOCATION
    constexpr auto pos = s::source_location::current();
    out[0] = pos.line() != 0;
    #if defined(CANN_ASC_STL_LIB_source_location)
    out[1] = 1;
    #else
    out[1] = 0;
    #endif
    #else
    out[0] = -1;
    #endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
