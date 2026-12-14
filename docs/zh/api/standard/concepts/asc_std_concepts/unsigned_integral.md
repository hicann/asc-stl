# asc::std::unsigned_integral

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

判断一个类型是否为不带符号的整数类型。这个条件也包含 bool。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool unsigned_integral = integral<T> && !signed_integral<T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept unsigned_integral = integral<T> && !signed_integral<T>;
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- T满足`integral<T>`且不满足`signed_integral<T>`；与标准定义一致，bool也满足此条件。

## 调用示例

### SIMT 编程：交并通道有效位

一维网格逐项处理两组无符号位掩码。泛型处理函数在编译期检查其操作对该实例类型成立，内核写回每项计算结果。

```cpp
#include <asc/std/concepts>

namespace concept_unsigned_integral {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::unsigned_integral<T>);
    return x & y;
}
}

__global__ void apply_unsigned_integral(const unsigned* left, const unsigned* right,
                          unsigned* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_unsigned_integral::select(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
