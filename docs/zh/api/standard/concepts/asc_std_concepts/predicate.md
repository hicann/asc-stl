# asc::std::predicate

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

判断给定参数能否调用一个条件函数，且返回值能用于真假判断。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class Fn, class... Args>
inline constexpr bool predicate = __predicate_impl<Fn, void, Args...>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class Fn, class... Args>
concept predicate = regular_invocable<Fn, Args...> && __boolean_testable<invoke_result_t<Fn, Args...>>;
}
```

Fn 是待检查的可调用对象类型，Args... 是传给它的参数类型。结果须能作为布尔条件使用。

## 约束说明

- Fn须满足regular_invocable<Fn,Args...>；调用结果可隐式转bool，且逻辑非结果也可作一致的布尔测试。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。IsPositive 对 int 返回 bool。Sink 接受 int 却返回 void，无法当成真假值。传入 int* 时连 IsPositive 的调用表达式也不成立。预期写入 `[1, 0, 0]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct IsPositive {
    CANN_ASC_STL_API bool operator()(int v) const { return v > 0; }
};
struct Sink { CANN_ASC_STL_API void operator()(int) const; };

extern "C" __global__ __vector__ void example_concepts_predicate(__gm__ int* out)
{
    out[0] = s::predicate<IsPositive, int>;
    out[1] = s::predicate<Sink, int>;
    out[2] = s::predicate<IsPositive, int*>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
