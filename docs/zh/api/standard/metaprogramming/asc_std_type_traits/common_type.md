# asc::std::common_type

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

头文件路径为：`<asc/std/type_traits>`。

`asc::std::common_type`计算一组类型的公共值类型。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

```cpp
namespace asc::std {
template<class... Types>
struct common_type;
} // namespace asc::std
```

## 约束说明

- 结果按类型退化和条件表达式等公共类型规则确定，多参数形式逐对合并；没有可用公共类型时不提供`type`。附加的const引用推导路径按当前语言模式启用。

## 调用示例

### SIMT 编程：提升混合输入的累加类型

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，写回累加结果。

```cpp
#include <asc/std/type_traits>

namespace traits_common_type {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Acc = typename asc::std::common_type<short, T>::type;
    return static_cast<Acc>(static_cast<short>(x)) + y;
}
}

__global__ void run_common_type(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_common_type::evaluate(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_type_traits.md)
