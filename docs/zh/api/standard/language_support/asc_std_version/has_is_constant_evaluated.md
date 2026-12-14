# CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED` 可以判断当前配置能否判断表达式是否正在常量求值。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

编译器支持可靠的常量求值检测时为 1。值为 0 时，不能依赖回退实现区分编译时与运行时。

## 调用示例

固定的对齐粒度在常量求值中计算，运行时对宽度向上取偶数；两条求值路径使用相同的 2 元素粒度。 输入 [0, 3, 7]，输出 [0, 4, 8]。

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED
#include <asc/std/type_traits>
#endif

#if CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED
CANN_ASC_STL_API constexpr unsigned pitch_alignment()
{
    return asc::std::is_constant_evaluated() ? 2u : sizeof(unsigned short);
}
#endif

__global__ void select_has_is_constant_evaluated(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
#if CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED
    constexpr unsigned alignment = pitch_alignment();
    const unsigned width = static_cast<unsigned>(input[row]);
    output[row] = static_cast<int>((width + alignment - 1) / alignment * alignment);
#else
    output[row] = (input[row] + 1) / 2 * 2;
#endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
