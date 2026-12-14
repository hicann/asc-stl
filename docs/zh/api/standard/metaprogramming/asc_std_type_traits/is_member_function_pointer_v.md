# asc::std::is_member_function_pointer_v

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

`asc::std::is_member_function_pointer_v`在编译期判断成员函数指针类型，以bool变量模板形式提供结果。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

以下声明摘要用公开特征类的`value`表示等价的常量值。

```cpp
namespace asc::std {
template<class T>
inline constexpr bool is_member_function_pointer_v = is_member_function_pointer<T>::value;
} // namespace asc::std
```

## 约束说明

- 提供特征类及其对应的 _v辅助形式。

## 调用示例

### SIMT 编程：按选定成员读取校准参数

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，写回去除偏置后的残差。 类型要求在实例化时检查。

```cpp
#include <asc/std/type_traits>

namespace traits_is_member_function_pointer_v {
struct Channel { int bias; CANN_ASC_STL_API int center(int v) const { return v - bias; } };
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    constexpr auto field = &Channel::center;
    static_assert(asc::std::is_member_function_pointer_v<decltype(field)>);
    const Channel ch{y};
    return (ch.*field)(x);
}
}

__global__ void run_is_member_function_pointer_v(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_is_member_function_pointer_v::evaluate(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_type_traits.md)
