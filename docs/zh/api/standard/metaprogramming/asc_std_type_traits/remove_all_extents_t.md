# asc::std::remove_all_extents_t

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

`asc::std::remove_all_extents_t`产生移除名称所指限定、引用或维度后的类型，以类型别名形式提供结果。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

```cpp
namespace asc::std {
template<class T>
using remove_all_extents_t = typename remove_all_extents<T>::type;
} // namespace asc::std
```

## 约束说明

- 本辅助形式与[`asc::std::remove_all_extents`](remove_all_extents.md)使用相同的类型前提和判定规则；结果对应特征类的`type`。

## 调用示例

### SIMT 编程：推导局部样本值类型

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，写回去除偏置后的残差。

```cpp
#include <asc/std/type_traits>

namespace traits_remove_all_extents_t {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Sample = asc::std::remove_all_extents_t<T[2][2]>;
    Sample baseline = y;
    return x - baseline;
}
}

__global__ void run_remove_all_extents_t(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_remove_all_extents_t::evaluate(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_type_traits.md)
