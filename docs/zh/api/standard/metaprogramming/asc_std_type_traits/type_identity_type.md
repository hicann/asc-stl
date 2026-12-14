# asc::std::type_identity::type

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

`asc::std::type_identity::type`提供该类型特征、映射或适配器计算出的成员类型。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

所属类型：[`asc::std::type_identity`](type_identity.md)。

```cpp
// asc::std::type_identity 类内的声明节选；模板形参和其他成员由所属类提供。
using type = T;
```

## 约束说明

- 成员`type`精确等于模板实参`T`，不移除引用或cv限定。

## 调用示例

### SIMT 编程：按输出类型选取下边界

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，写回较小候选值。

```cpp
#include <asc/std/type_traits>

namespace traits_type_identity_type {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Output = typename asc::std::type_identity<T>::type;
    const Output value = x < y ? x : y;
    return value;
}
}

__global__ void run_type_identity_type(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_type_identity_type::evaluate(left[i], right[i]);
    }
}
```

## 关联API

- [`asc::std::type_identity`](type_identity.md)
- [本头文件的接口列表](asc_std_type_traits.md)
