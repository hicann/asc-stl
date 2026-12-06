# asc::std::semiregular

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

判断对象能否默认构造、复制、移动和交换。该条件没有相等比较要求。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool semiregular = copyable<T> && default_initializable<T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept semiregular = copyable<T> && default_initializable<T>;
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- T同时满足`copyable<T>`和`default_initializable<T>`。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。Record 和 int 都能默认初始化及复制。Count 只有带 int 实参的构造函数，缺少默认初始化。这个检查不需要为 Record 定义相等比较。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Record { int id; };
struct Count { CANN_ASC_STL_API explicit Count(int); };

extern "C" __global__ __vector__ void example_concepts_semiregular(__gm__ int* out)
{
    out[0] = s::semiregular<Record>;
    out[1] = s::semiregular<Count>;
    out[2] = s::semiregular<int>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
