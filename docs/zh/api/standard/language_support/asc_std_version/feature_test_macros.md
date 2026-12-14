# CANN_ASC_STL_LIB_*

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

查询本库满足的标准特性修订版本。[完整清单](../../../../guide/std_feature_test.md)列出标准名、值、条件和未报告原因。

## 声明

对象式宏，满足对应标准修订时定义为标准年月整数，未满足时不定义。名称映射为 `__cpp_lib_x` → `CANN_ASC_STL_LIB_x`。

## 约束说明

查询当前翻译单元的语言、编译器及执行配置；不代表宿主 std 或产品发布版本。

## 调用示例

每线程组装行长度和 4 个保护元素。版本达到 to_array 所需修订时，用数组生成两段长度；较早配置直接相加。 输入 [3, 0, 8]，输出 [7, 4, 12]。

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if defined(CANN_ASC_STL_LIB_to_array) && CANN_ASC_STL_LIB_to_array >= 201907L
#include <asc/std/array>
#endif

__global__ void select_feature_test_macros(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int width = input[row];
#if defined(CANN_ASC_STL_LIB_to_array) && CANN_ASC_STL_LIB_to_array >= 201907L
    int segments[] = {width, 4};
    const auto lengths = asc::std::to_array(segments);
    output[row] = lengths[0] + lengths[1];
#else
    output[row] = width + 4;
#endif
}
```

## 关联API

- [本头文件的接口列表](asc_std_version.md)

当前设备编译配置下，18 个能力开关中有两个随语言模式变化。C++17 中 `CANN_ASC_STL_HAS_NATIVE_CONCEPTS` 与 `CANN_ASC_STL_HAS_FORMAT` 均为 0，C++20 中均为 1。其余 16 个开关在这两种模式下均为 1。

- [类型、调用与元组的修订宏](type_revision_macros.md)
- [算法、数值与工具的修订宏](algorithm_revision_macros.md)
- [依赖编译条件的修订宏](conditional_revision_macros.md)
