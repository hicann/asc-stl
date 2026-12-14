# CANN_ASC_STL_HAS_FORMAT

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_FORMAT` 可以判断当前配置能否在编译期检查格式字符串。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

C++17 下为 0。C++20 及以上模式中，编译器支持 `consteval`（标准特性宏或毕昇关键字检测）时为 1。`format_to_n_result` 可单独查询。

## 调用示例

将单数字分块号编码为 T 后跟一位十进制数字。C++20 走有界格式化，C++17 直接写同一位数字。输出标签第二个字节的 ASCII 值。 输入 [0, 3, 9]，输出 [48, 51, 57]。

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_FORMAT
#include <asc/std/format>
#endif

__global__ void select_has_format(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int id = input[row];
    char tag[2];
#if CANN_ASC_STL_HAS_FORMAT
    asc::std::format_to_n(tag, 2, "T{}", id);
    output[row] = tag[1];
#else
    tag[0] = 'T';
    tag[1] = static_cast<char>('0' + id);
    output[row] = tag[1];
#endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
