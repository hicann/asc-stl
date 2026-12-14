# asc::std::is_trivially_destructible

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

`asc::std::is_trivially_destructible`在编译期判断给定操作是否能够平凡地可析构。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

```cpp
namespace asc::std {
template<class T> struct is_trivially_destructible;
} // namespace asc::std
```

## 约束说明

- 提供特征类和 _v辅助形式。

实现优先使用`__is_trivially_destructible`；否则GCC可通过已有的`__has_trivial_destructor`结合可析构判定实现，包括缺少`__has_builtin`的GCC版本。析构函数被删除时结果仍为false。

## 调用示例

### SIMT 编程：构造局部累加或候选状态

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，写回较大候选值。 类型要求在实例化时检查。

```cpp
#include <asc/std/type_traits>

namespace traits_is_trivially_destructible {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    static_assert(asc::std::is_trivially_destructible<T>::value);
    T candidate(x);
    return candidate < y ? y : candidate;
}
}

__global__ void run_is_trivially_destructible(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_is_trivially_destructible::evaluate(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_type_traits.md)
