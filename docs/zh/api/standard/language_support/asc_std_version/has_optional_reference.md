# CANN_ASC_STL_HAS_OPTIONAL_REFERENCE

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_OPTIONAL_REFERENCE` 可以判断当前配置能否用 `optional<T&>` 保存对现有对象的可选引用。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

本版本在 C++17 和 C++20 下均将该宏定义为 1。

## 调用示例

负数表示缺失的可校准通道。可选引用绑定有效值并原位加 1；缺失项保持哨兵 -1。 输入 [3, -1, 0]，输出 [4, -1, 1]。

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_OPTIONAL_REFERENCE
#include <asc/std/optional>
#endif

__global__ void select_has_optional_reference(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int value = input[row];
#if CANN_ASC_STL_HAS_OPTIONAL_REFERENCE
    auto channel = value >= 0 ? asc::std::optional<int&>{value} : asc::std::optional<int&>{};
    if (channel) {
        ++*channel;
    }
    output[row] = value;
#else
    output[row] = value >= 0 ? value + 1 : value;
#endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
