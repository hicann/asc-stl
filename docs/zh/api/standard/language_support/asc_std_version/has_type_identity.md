# CANN_ASC_STL_HAS_TYPE_IDENTITY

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_TYPE_IDENTITY` 可以判断当前配置能否用 `type_identity_t<T>` 保留类型 `T` 的引用和限定符。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

本版本在 C++17 和 C++20 下均将该宏定义为 1。

## 调用示例

让模板的阈值参数服从首参数推导出的类型，按 8 裁剪分块宽度。备用路径直接在 int 中比较。 输入 [3, 14, 0]，输出 [3, 8, 0]。

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_TYPE_IDENTITY
#include <asc/std/type_traits>
#endif

#if CANN_ASC_STL_HAS_TYPE_IDENTITY
template <class T>
CANN_ASC_STL_API T capped_width(T width, asc::std::type_identity_t<T> limit)
{
    return width < limit ? width : limit;
}
#endif

__global__ void select_has_type_identity(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
#if CANN_ASC_STL_HAS_TYPE_IDENTITY
    output[row] = capped_width(input[row], 8u);
#else
    output[row] = input[row] < 8 ? input[row] : 8;
#endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
