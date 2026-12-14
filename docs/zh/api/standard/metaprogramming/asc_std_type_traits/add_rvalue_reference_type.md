# asc::std::add_rvalue_reference::type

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

`asc::std::add_rvalue_reference::type`提供该类型特征、映射或适配器计算出的成员类型。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

所属类型：[`asc::std::add_rvalue_reference`](add_rvalue_reference.md)。

```cpp
// asc::std::add_rvalue_reference 类内的声明节选；模板形参和其他成员由所属类提供。
using type = add_rvalue_reference_t<T>;
```

## 约束说明

- 成员`type`为所属特征类计算的结果。当`T`可以形成引用时，结果按`T&&`及引用折叠规则确定；左值引用输入仍折叠为左值引用，无法形成引用的类型保持`T`。

## 调用示例

### SIMT 编程：为校准样本构造访问类型

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，写回去除偏置后的残差。

```cpp
#include <asc/std/type_traits>

namespace traits_add_rvalue_reference_type {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using View = typename asc::std::add_rvalue_reference<T>::type;
    View value = static_cast<T&&>(x);
    return value - y;
}
}

__global__ void run_add_rvalue_reference_type(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_add_rvalue_reference_type::evaluate(left[i], right[i]);
    }
}
```

## 关联API

- [`asc::std::add_rvalue_reference`](add_rvalue_reference.md)
- [本头文件的接口列表](asc_std_type_traits.md)
