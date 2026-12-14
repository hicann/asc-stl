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

低两位描述宽度编码：位 0 选择倍率，位 1 给出二元宽度。倍率只可能为 0 或 1，因此默认分支不可达。 输入 [3, 0, 2]，输出 [6, 0, 2]。

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_UNREACHABLE
#include <asc/std/utility>
#endif

__global__ void select_has_unreachable(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned bits = static_cast<unsigned>(input[row]);
    const int width = bits & 2u;
#if CANN_ASC_STL_HAS_UNREACHABLE
    switch (bits & 1u) {
    case 0: output[row] = width; break;
    case 1: output[row] = width * 3; break;
    default: asc::std::unreachable();
    }
#else
    output[row] = (bits & 1u) ? width * 3 : width;
#endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
