# asc::std::reduce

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

将一个范围的元素合并为一个值。默认相加，可指定初值和二元运算。当前实现按输入顺序读取元素。

本页说明顺序执行的重载。Device并行提交入口为[`asc::parallel::reduce`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_reduce.md)，其参数、状态返回和完成条件见对应页面。

标准语义参考：[cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class InputIterator, class T, class BinaryO> [[nodiscard]] constexpr T reduce(InputIterator first, InputIterator last, T init, BinaryO binary_op);
} // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型2

```cpp
namespace asc::std {
template<class InputIterator, class T> [[nodiscard]] constexpr T reduce(InputIterator first, InputIterator last, T init);
} // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型3

```cpp
namespace asc::std {
template<class InputIterator> [[nodiscard]] constexpr typename iterator_traits<InputIterator>::value_type reduce(InputIterator first, InputIterator last);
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
| `BinaryO` | 接受当前累加值和一个输入元素的函数或函数对象类型。其结果须能赋回 `T`。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `init` | 输入 | 累加的起始值。输入为空时，函数直接返回此值。 |
| `binary_op` | 输入 | 二元归约运算对象，按binary_op(当前累加值, 当前元素)逐步合并；省略该参数的重载使用`operator+`。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `T` | 归约初值、中间累加值与返回结果的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `init` | 输入 | 累加的起始值。输入为空时，函数直接返回此值。 |

### 原型3的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `T` | 从 `init` 开始，使用 `binary_op` 合并所有元素所得的值。 |
| 原型2 | `T` | 初值与所有输入元素的和。 |
| 原型3 | `typename iterator_traits<InputIterator>::value_type` | 输入元素的和。从元素类型的值初始化对象开始累加。 |

## 约束说明

- `[first, last)`须为有效的可读输入范围。
- 当前实现按输入顺序归约，使用`operator+`或`binary_op`更新累加值；运算结果须可赋回结果类型。
- 无初值重载使用输入元素值类型的值初始化对象作为初值；空范围返回初值。

## 调用示例

单核调用时，`out` 至少容纳 6 个 `int`。两个 int 指针界定三个元素。省略初值时从 0 开始相加得到 9。传入初值 10 得到 19。再传入乘法并把初值改为 1，结果为 24。另外三次均传入空区间。未给初值时返回值初始化的 int（0），指定初值时分别保留 −7 和 5。预期依次写入 `[9, 19, 24, 0, -7, 5]`。

```cpp
#include <asc/std/numeric>
#include <asc/std/functional>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_reduce(__gm__ int* out)
{
    int data[] = {2, 3, 4};
    out[0] = s::reduce(data, data + 3);
    out[1] = s::reduce(data, data + 3, 10);
    out[2] = s::reduce(data, data + 3, 1, s::multiplies<int>{});
    out[3] = s::reduce(data, data);
    out[4] = s::reduce(data, data, -7);
    out[5] = s::reduce(data, data, 5, s::multiplies<int>{});
}
```

## 关联API

- [`asc::device_policy`](../../../runtime/execution_policies_and_status/asc_execution_policy_h/device_policy.md)：指定Stream、临时存储和执行要求的Device执行策略。
