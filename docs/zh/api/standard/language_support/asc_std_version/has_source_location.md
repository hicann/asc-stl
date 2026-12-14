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

### SIMT

有效宽度的诊断码为 0，负宽度记录源码行号。设备子集只读取 line()；完整修订宏仅控制 Host 是否还能记录字符串信息。 输入 [0, -1]，按所示片段行号输出 [0, 14]。

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_SOURCE_LOCATION
#include <asc/std/source_location>
#endif

__global__ void select_has_source_location(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
#if CANN_ASC_STL_HAS_SOURCE_LOCATION
    const auto here = asc::std::source_location::current();
    output[row] = input[row] < 0 ? static_cast<int>(here.line()) : 0;
#else
    output[row] = input[row] < 0 ? -1 : 0;
#endif
}
```

### HOST

Host 为非法宽度选择诊断级别。级别 2 可记录文件和函数，级别 1 仅要求行号；合法宽度返回 0。输入 -1 在此配置的 C++17 返回 1、C++20 返回 2。

```cpp
#include <asc/std/version>
#if CANN_ASC_STL_HAS_SOURCE_LOCATION
#include <asc/std/source_location>
#endif

long long prepare_host_location(int width)
{
    if (width >= 0) {
        return 0;
    }
#if defined(CANN_ASC_STL_LIB_source_location) && CANN_ASC_STL_LIB_source_location >= 201907L
    const auto site = asc::std::source_location::current();
    return site.file_name()[0] != 0 && site.function_name()[0] != 0 ? 2 : -1;
#elif CANN_ASC_STL_HAS_SOURCE_LOCATION
    return asc::std::source_location::current().line() != 0 ? 1 : -1;
#else
    return -1;
#endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
