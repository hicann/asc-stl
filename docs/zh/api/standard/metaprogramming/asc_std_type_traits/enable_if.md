# asc::std::enable_if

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

`enable_if<B, T>`仅在条件成立时提供`type`，用于C++17重载约束。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

### 主模板声明

```cpp
namespace asc::std {
template<bool B, class T = void> struct enable_if;
} // namespace asc::std
```

### 偏特化声明

```cpp
namespace asc::std {
template<class T> struct enable_if<true, T>;
} // namespace asc::std
```

## 约束说明

- `B`为编译期布尔条件；仅当`B == true`时提供成员类型`type`，其类型为`T`。
- `T`默认为`void`；`B == false`时访问`type`不合法，可用于模板替换时排除不满足条件的重载。

## 调用示例

### SIMT 编程：约束整数掩码内核

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，写回按位与的结果。

```cpp
#include <asc/std/type_traits>

namespace traits_enable_if {
template<class T, typename asc::std::enable_if<asc::std::is_integral_v<T>, int>::type = 0>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    return x & y;
}
}

__global__ void run_enable_if(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_enable_if::evaluate(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_type_traits.md)
