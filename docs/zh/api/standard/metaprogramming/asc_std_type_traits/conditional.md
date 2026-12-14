# asc::std::conditional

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

`conditional<B, T, U>`按编译期布尔值在两个类型之间选择。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

### 主模板声明

```cpp
namespace asc::std {
template<bool B, class If, class Then> struct conditional;
} // namespace asc::std
```

### 偏特化声明

```cpp
namespace asc::std {
template<class If, class Then> struct conditional<false, If, Then>;
} // namespace asc::std
```

## 约束说明

- `B`为编译期布尔条件；为`true`时成员类型`type`为`If`，为`false`时为`Then`。
- 偏特化为主模板在`B == false`时提供另一种定义，不是第二个函数重载。

## 调用示例

### SIMT 编程：选择累加器宽度

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，写回累加结果。

```cpp
#include <asc/std/type_traits>

namespace traits_conditional {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Acc = typename asc::std::conditional<(sizeof(T) < sizeof(int)), int, T>::type;
    return static_cast<Acc>(x) + static_cast<Acc>(y);
}
}

__global__ void run_conditional(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_conditional::evaluate(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_type_traits.md)

[完整使用示例](../../../../../../examples/standard/tuple_traits/README.md)。
