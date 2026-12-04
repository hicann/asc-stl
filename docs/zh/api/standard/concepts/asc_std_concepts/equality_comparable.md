# asc::std::equality_comparable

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

判断同类型的两个值能否使用相等和不等运算符比较，且结果可用于条件判断。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool equality_comparable = __weakly_equality_comparable_with<T, T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept equality_comparable = __weakly_equality_comparable_with<T, T>;
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- 对T的const左值引用执行==和!=有效，结果可按布尔测试；值的相等关系还须满足自反性、对称性和传递性。条件查询不自动证明这些等价关系语义。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。int 的相等与不等比较都有效。Record 只有数据成员，没有声明比较运算；指向只读 int 的指针仍可比较地址。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Record { int id; };

extern "C" __global__ __vector__ void example_concepts_equality_comparable(__gm__ int* out)
{
    out[0] = s::equality_comparable<int>;
    out[1] = s::equality_comparable<Record>;
    out[2] = s::equality_comparable<const int*>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
