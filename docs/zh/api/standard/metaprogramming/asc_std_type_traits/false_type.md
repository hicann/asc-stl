# asc::std::false_type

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

`asc::std::false_type`表示编译期假值类型。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

```cpp
namespace asc::std {
using false_type = integral_constant<bool, false>;
}  // namespace asc::std
```

## 约束说明

- 此名称是`integral_constant<bool, false>`的类型别名，可通过该类型访问常量包装器的成员；`value`为`false`。

## 调用示例

### SIMT 编程：选择是否融合偏置

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，按示例中的类型规则写回该记录的结果。

```cpp
#include <asc/std/type_traits>

namespace traits_false_type {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using UseBias = asc::std::false_type;
    if constexpr (UseBias::value) {
        return x + y;
    }
    return x;
}
}

__global__ void run_false_type(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_false_type::evaluate(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_type_traits.md)
