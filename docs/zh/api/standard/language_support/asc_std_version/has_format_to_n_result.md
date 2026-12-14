# CANN_ASC_STL_HAS_FORMAT_TO_N_RESULT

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_FORMAT_TO_N_RESULT` 可以判断当前配置能否用 `format_to_n_result` 保存输出位置和完整输出长度。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

本版本在 C++17 和 C++20 下均将该宏定义为 1。

## 调用示例

描述符最多保存两个诊断字符。输入为完整文本宽度，以 format_to_n_result 分别记录实际写入终点和完整长度，从中输出可发布的字符数。 输入 [0, 1, 4]，输出 [0, 1, 2]。

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_FORMAT_TO_N_RESULT
#include <asc/std/format>
#endif

__global__ void select_has_format_to_n_result(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int total = input[row];
    const int kept = total < 2 ? total : 2;
#if CANN_ASC_STL_HAS_FORMAT_TO_N_RESULT
    char field[2];
    asc::std::format_to_n_result<char*> result{field + kept, total};
    output[row] = static_cast<int>(result.out - field);
#else
    output[row] = kept;
#endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
