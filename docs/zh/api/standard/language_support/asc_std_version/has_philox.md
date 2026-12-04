# CANN_ASC_STL_HAS_PHILOX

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_PHILOX` 可以判断当前配置能否使用基于计数器的 Philox 随机数引擎。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

本版本在 C++17 和 C++20 下均将该宏定义为 1。

## 调用示例

`out` 指向全局内存，可写入 3 个 `int`。此宏取 1，提供基于计数器的 Philox 引擎。两个预定义类型分别采用 32 位和 64 位字。philox4x32 的 round_count 表明每次变换执行 10 轮。预期写入 `[32, 64, 10]`。

```cpp
#include <asc/std/version>
#include <asc/std/random>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_philox(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_PHILOX
    out[0] = s::philox4x32::word_size;
    out[1] = s::philox4x64::word_size;
    out[2] = s::philox4x32::round_count;
    #else
    out[0] = -1;
    #endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
