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

### SIMT 编程：按可调用门控过滤特征

一维网格逐项处理两组整数数据。泛型处理函数在编译期检查其操作对该实例类型成立，内核写回每项计算结果。

```cpp
#include <asc/std/concepts>

namespace concept_invocable {
struct Positive {
    CANN_ASC_STL_API bool operator()(int value) const noexcept { return value > 0; }
};

template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::invocable<Positive, T>);
    return Positive{}(x) ? x : T(0);
}
}

__global__ void apply_invocable(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_invocable::select(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
