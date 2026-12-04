# asc::std::swappable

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

头文件路径为：`<asc/std/concepts>`。

判断两个同类型的左值能否通过 `asc::std::ranges::swap` 交换。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool swappable = __swappable_impl<T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept swappable = requires(T& left, T& right) { ::asc::std::ranges::__swap_cpo{}(left, right); };
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- ranges::swap可用于两个T左值；是否可用按ADL、等长数组及移动交换分派确定。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。两个可写 int 能交换值，两个 const int 不能。等长 int 数组也能通过逐元素交换完成操作。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_swappable(__gm__ int* out)
{
    out[0] = s::swappable<int>;
    out[1] = s::swappable<const int>;
    out[2] = s::swappable<int[2]>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
