# asc::std::common_reference_t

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

`asc::std::common_reference_t`计算一组类型共同可用的引用类型，以类型别名形式提供结果。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

```cpp
namespace asc::std {
template<class ...Types> using common_reference_t = typename common_reference<Types...>::type;
} // namespace asc::std
```

## 约束说明

- 本辅助形式与[`asc::std::common_reference`](common_reference.md)使用相同的类型前提和判定规则；结果对应特征类的`type`。

## 调用示例

### SIMT 编程：读取混合引用的下边界

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，写回较小候选值。

```cpp
#include <asc/std/type_traits>

namespace traits_common_reference_t {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Ref = asc::std::common_reference_t<T&, const T&>;
    Ref lo = x < y ? x : y;
    return lo;
}
}

__global__ void run_common_reference_t(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_common_reference_t::evaluate(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_type_traits.md)
