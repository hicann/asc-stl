# asc::std::transform_reduce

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

头文件路径为：`<asc/std/numeric>`。

变换一个范围的每个元素，或组合两个范围中对应的元素，然后把这些结果依次并入初值。默认的双范围形式计算各对元素的乘积之和，再加上初值。

本页说明顺序执行的重载。Device并行提交入口为[`asc::parallel::transform_reduce`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_transform_reduce.md)，其参数、状态返回和完成条件见对应页面。

标准语义参考：[cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class InputIterator, class T, class BinaryO, class UnaryO> [[nodiscard]] constexpr T transform_reduce(InputIterator first, InputIterator last, T initial, BinaryO reduce_operation, UnaryO transform_operation);
} // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型2

```cpp
namespace asc::std {
template<class InputIterator1, class InputIterator2, class T, class BinaryOp1, class BinaryOp2> [[nodiscard]] constexpr T transform_reduce(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, T initial, BinaryOp1 reduce_operation, BinaryOp2 transform_op);
} // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型3

```cpp
namespace asc::std {
template<class InputIterator1, class InputIterator2, class T> [[nodiscard]] constexpr T transform_reduce(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, T initial);
} // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `T` | 归约初值、中间累加值与返回结果的类型。 |
| `BinaryO` | 把逐项变换结果并入累加值的二元归约运算可调用对象类型。 |
| `UnaryO` | 作用于单个输入元素的一元变换可调用对象类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `initial` | 输入 | 累加的起始值。输入为空时，函数直接返回此值。 |
| `reduce_operation` | 输入 | 二元归约运算对象，把逐项变换或组合的结果并入当前累加值。 |
| `transform_operation` | 输入 | 一元变换运算对象，先作用于第一个范围的每个元素，再参与归约。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator1` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `InputIterator2` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `T` | 归约初值、中间累加值与返回结果的类型。 |
| `BinaryOp1` | 把逐项组合结果并入累加值的二元归约运算可调用对象类型。 |
| `BinaryOp2` | 组合两个输入范围对应位置元素的二元变换可调用对象类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first1` | 输入 | 第一个输入范围的起始迭代器或指针。 |
| `last1` | 输入 | 第一个输入范围的结束位置，不包含该位置。 |
| `first2` | 输入 | 第二个输入范围的起始迭代器；该范围长度不得小于第一个范围。 |
| `initial` | 输入 | 累加的起始值。输入为空时，函数直接返回此值。 |
| `reduce_operation` | 输入 | 二元归约运算对象，把逐项变换或组合的结果并入当前累加值。 |
| `transform_op` | 输入 | 二元组合运算对象，作用于两个范围中对应位置的元素。 |

### 原型3的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator1` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `InputIterator2` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `T` | 归约初值、中间累加值与返回结果的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first1` | 输入 | 第一个输入范围的起始迭代器或指针。 |
| `last1` | 输入 | 第一个输入范围的结束位置，不包含该位置。 |
| `first2` | 输入 | 第二个输入范围的起始迭代器；该范围长度不得小于第一个范围。 |
| `initial` | 输入 | 累加的起始值。输入为空时，函数直接返回此值。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `T` | 初值与每个元素的变换结果经 `reduce_operation` 合并后的值。 |
| 原型2 | `T` | 初值与每一对元素的 `transform_op` 结果经 `reduce_operation` 合并后的值。 |
| 原型3 | `T` | 初值与各对元素乘积之和。 |

## 约束说明

- 单输入范围须为有效的可读范围；双输入范围形式要求`first2`起至少具有`[first1, last1)`中元素数量的可读元素。
- 先对单个输入或两个对应输入执行变换，再将结果与初值归约；运算结果须可赋回`T`。
- 当前实现按输入顺序处理；变换和归约操作不得修改输入范围或使迭代器失效。

## 调用示例

单核调用时，`out` 至少容纳 6 个 `int`。前两次读取两段 int 输入。默认用乘法配对、加法合并，结果为 24。显式交换这两个运算的作用，得到 (2+4)×(3+5) = 48。单区间重载先对每个元素取负再加到 10 上，得到 5。双区间两个重载和单区间重载分别传入空输入。它们都直接返回初值，此时无元素可供转换。预期依次写入 `[24, 48, 5, -7, -5, 6]`。

```cpp
#include <asc/std/numeric>
#include <asc/std/functional>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_transform_reduce(__gm__ int* out)
{
    int a[] = {2, 3};
    int b[] = {4, 5};
    out[0] = s::transform_reduce(a, a + 2, b, 1);
    out[1] = s::transform_reduce(a, a + 2, b, 1,
        s::multiplies<int>{}, s::plus<int>{});
    out[2] = s::transform_reduce(a, a + 2, 10,
        s::plus<int>{}, s::negate<int>{});
    out[3] = s::transform_reduce(a, a, b, -7);
    out[4] = s::transform_reduce(a, a, b, -5, s::plus<int>{}, s::multiplies<int>{});
    out[5] = s::transform_reduce(a, a, 6, s::plus<int>{}, s::negate<int>{});
}
```

## 关联API

- [`asc::device_policy`](../../../runtime/execution_policies_and_status/asc_execution_policy_h/device_policy.md)：指定Stream、临时存储和执行要求的Device执行策略。
