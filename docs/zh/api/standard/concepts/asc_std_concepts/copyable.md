# asc::std::copyable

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

判断对象是否支持复制构造、复制赋值以及移动和交换。复制后可以分别使用原对象和副本。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool copyable = __copyable_impl<T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept copyable = copy_constructible<T> && movable<T> && assignable_from<T&, T&> && assignable_from<T&, const T&> &&
    assignable_from<T&, const T>;
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- T须满足copy_constructible和movable，并可把T&、const T&和const T赋给T&。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。int 可复制构造，也可复制赋值。const int 虽能复制构造，之后不能赋值；Handle 删除了复制操作。预期写入 `[1, 0, 0]`。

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

extern "C" __global__ __vector__ void example_concepts_copyable(__gm__ int* out)
{
    out[0] = s::copyable<int>;
    out[1] = s::copyable<const int>;
    out[2] = s::copyable<Handle>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
