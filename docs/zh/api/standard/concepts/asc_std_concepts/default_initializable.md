# asc::std::default_initializable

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

判断对象能否在没有实参时初始化，既可使用空花括号，也可省略初始化器。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool default_initializable =
    constructible_from<T> && __brace_default_initializable<T> && __default_initializable<T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept default_initializable = constructible_from<T> && requires { T{}; } && __default_initializable<T>;
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- T满足`constructible_from<T>`，T{}有效且对T执行无实参默认初始化有效；只满足零初始化或值初始化不充分。

## 调用示例

### SIMT 编程：初始化双输入累加器

一维网格逐项处理两组整数数据。泛型处理函数在编译期检查其操作对该实例类型成立，内核写回每项计算结果。

```cpp
#include <asc/std/concepts>

namespace concept_default_initializable {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::default_initializable<T>);
    T sum{};
    sum += x;
    sum += y;
    return sum;
}
}

__global__ void apply_default_initializable(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_default_initializable::select(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
