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

`out` 指向全局内存，可写入 2 个 `int`。先检查修订宏是否定义、是否至少达到 201907L，再对 int[2] 使用 to_array。当前实现写入年月整数 201907 和复制所得的第二个值 4。预期写入 `[201907, 4]`。

```cpp
#include <asc/std/version>
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_feature_test_macros(__gm__ int* out)
{
    #if defined(CANN_ASC_STL_LIB_to_array) && CANN_ASC_STL_LIB_to_array >= 201907L
    int source[]{2, 4};
    auto values = s::to_array(source);
    out[0] = static_cast<int>(CANN_ASC_STL_LIB_to_array);
    out[1] = values[1];
    #else
    out[0] = 0;
    out[1] = 0;
    #endif
}
```

## 关联API

- [本头文件的接口列表](asc_std_version.md)

当前设备编译配置下，18 个能力开关中有两个随语言模式变化。C++17 中 `CANN_ASC_STL_HAS_NATIVE_CONCEPTS` 与 `CANN_ASC_STL_HAS_FORMAT` 均为 0，C++20 中均为 1。其余 16 个开关在这两种模式下均为 1。

- [类型、调用与元组的修订宏](type_revision_macros.md)
- [算法、数值与工具的修订宏](algorithm_revision_macros.md)
- [依赖编译条件的修订宏](conditional_revision_macros.md)
