# asc::std::move_constructible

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

判断是否能从同类型右值直接或隐式构造对象。如果复制构造函数也接受该右值，这项检查同样可以成立。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool move_constructible = constructible_from<T, T> && convertible_to<T, T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept move_constructible = constructible_from<T, T> && convertible_to<T, T>;
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- T同时满足constructible_from<T,T>与convertible_to<T,T>；初始化须符合移动构造的语义要求。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。Handle 接受右值进行移动构造。内建数组不能整体移动构造。const int 可从同类型右值构造，因为该检查允许复制值。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Handle {
    Handle() = default;
    Handle(Handle&&) = default;
    Handle& operator=(Handle&&) = default;
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
};

extern "C" __global__ __vector__ void example_concepts_move_constructible(__gm__ int* out)
{
    out[0] = s::move_constructible<Handle>;
    out[1] = s::move_constructible<int[2]>;
    out[2] = s::move_constructible<const int>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
