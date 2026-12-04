# asc::std::relation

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

判断一个二元条件能否用于两种元素类型。两边都为同一类型或分别为两种类型时，都应可以调用。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class R, class T, class U>
inline constexpr bool relation =
    predicate<R, T, T> && predicate<R, U, U> && predicate<R, T, U> && predicate<R, U, T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class R, class T, class U>
concept relation =
    predicate<R, T, T> && predicate<R, U, U> && predicate<R, T, U> && predicate<R, U, T>;
}
```

R 是二元判定函数的类型，T、U 是元素类型。检查使用 (T,T)、(U,U)、(T,U)、(U,T) 作为实参时能否得到可用的布尔结果。

## 约束说明

- R须对T/T、U/U、T/U及U/T四种参数组合均满足predicate，不能只验证一种跨类型调用。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。Equal 使用两个 int 参数，short 也可参与。int* 不能转为 int，所以混合指针的调用失败。关系要求两种同型和两种混合次序都可调用。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Equal {
    CANN_ASC_STL_API bool operator()(int a, int b) const { return a == b; }
};

extern "C" __global__ __vector__ void example_concepts_relation(__gm__ int* out)
{
    out[0] = s::relation<Equal, int, short>;
    out[1] = s::relation<Equal, int, int*>;
    out[2] = s::relation<Equal, int, int>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
