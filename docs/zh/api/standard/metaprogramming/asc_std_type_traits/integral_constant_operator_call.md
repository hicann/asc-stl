# asc::std::integral_constant::`operator()`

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

`asc::std::integral_constant::operator()`按值返回该特化保存的编译期常量。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 函数原型

所属类型：[`asc::std::integral_constant`](integral_constant.md)。

```cpp
// asc::std::integral_constant 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr value_type operator()() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `value_type` | 返回该编译期常量包装器保存的值。 |

## 约束说明

- 调用不接受参数，不修改对象，并以`value_type`按值返回模板实参`V`；可用于常量表达式。

## 调用示例

### SIMT 编程：展开定宽描述符的索引

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，按示例中的类型规则写回该记录的结果。

```cpp
#include <asc/std/type_traits>

namespace traits_integral_constant_operator_call {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Width = asc::std::integral_constant<unsigned, 4>;
    return x * static_cast<T>(Width{}()) + y;
}
}

__global__ void run_integral_constant_operator_call(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_integral_constant_operator_call::evaluate(left[i], right[i]);
    }
}
```

## 关联API

- [`asc::std::integral_constant`](integral_constant.md)
- [本头文件的接口列表](asc_std_type_traits.md)
