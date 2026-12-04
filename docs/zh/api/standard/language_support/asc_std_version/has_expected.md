# CANN_ASC_STL_HAS_EXPECTED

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_EXPECTED` 可以判断当前配置能否用 `expected<T, E>` 保存一个值或一个错误。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

本版本在 C++17 和 C++20 下均将该宏定义为 1。

## 调用示例

`out` 指向全局内存，可写入 3 个 `int`。此宏取 1，提供 expected 的非抛异常操作。第一个 int 是成功值，第二个 int 是错误类型。错误对象保存 4，读取 value_or(-1) 得到后备值，读取 error() 得到 4。预期写入 `[7, -1, 4]`。

```cpp
#include <asc/std/version>
#include <asc/std/expected>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_expected(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_EXPECTED
    s::expected<int, int> good{7};
    s::expected<int, int> bad{s::unexpect, 4};
    out[0] = good.value_or(-1);
    out[1] = bad.value_or(-1);
    out[2] = bad.error();
    #else
    out[0] = -1;
    #endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
