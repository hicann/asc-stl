# asc::std::invocable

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

判断给定的实参类型能否调用一个函数、函数对象或成员指针。此检查在编译期完成。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class Fn, class... Args>
inline constexpr bool invocable = is_invocable_v<Fn, Args...>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class Fn, class... Args>
concept invocable = requires(Fn&& function, Args&&... arguments) {
    ::asc::std::invoke(::asc::std::forward<Fn>(function), ::asc::std::forward<Args>(arguments)...);
};
}
```

Fn 可以是函数、函数对象或成员指针。Args... 按调用顺序给出零个或多个参数类型。

## 约束说明

- 按INVOKE规则对转发后的Fn与Args...调用有效，支持普通可调用对象以及符合规则的成员指针调用。

## 调用示例

单核调用时，`out` 至少容纳 5 个 `int`。IsPositive 接受一个 int，不能接收 int 指针。数据成员指针配合 Record 左值也可由 invoke 读取，对应第三项为真。 Binary 是接收 int 和 const int* 的函数指针。完整参数列表可调用，省略两个参数不可调用。预期写入 `[1, 0, 1, 1, 0]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct IsPositive {
    CANN_ASC_STL_API bool operator()(int v) const { return v > 0; }
};
struct Record { int id; };

using Binary = int (*)(int, const int*);

extern "C" __global__ __vector__ void example_concepts_invocable(__gm__ int* out)
{
    out[0] = s::invocable<IsPositive, int>;
    out[1] = s::invocable<IsPositive, int*>;
    out[2] = s::invocable<int Record::*, Record&>;
    out[3] = s::invocable<Binary, int, const int*>;
    out[4] = s::invocable<Binary>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
