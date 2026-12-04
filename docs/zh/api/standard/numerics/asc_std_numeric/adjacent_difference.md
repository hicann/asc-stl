# asc::std::adjacent_difference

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

原样写出首元素。从第二个元素开始，写出当前元素减去前一元素的差，或写出 `binary_op(当前元素, 前一元素)` 的结果。

本页说明顺序执行的重载。Device并行提交入口为[`asc::parallel::adjacent_difference`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_adjacent_difference.md)，其参数、状态返回和完成条件见对应页面。

标准语义参考：[cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class BinaryOperation> constexpr OutputIterator adjacent_difference(InputIterator first, InputIterator last, OutputIterator result, BinaryOperation binary_op);
} // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型2

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator> constexpr OutputIterator adjacent_difference(InputIterator first, InputIterator last, OutputIterator result);
} // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `OutputIterator` | 可写入结果并递增的迭代器类型，例如指向输出数组的 `int*`。 |
| `BinaryOperation` | 计算相邻差分的二元运算可调用对象类型：接受当前项与前一项，返回差分结果。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `result` | 输出 | 输出范围的起点。每个输入元素写出一个结果，调用方需预留相应数量的位置。 |
| `binary_op` | 输入 | 二元差分运算对象，按binary_op(当前项, 前一项)计算相邻元素差分；省略该参数的重载使用`operator-`。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `OutputIterator` | 可写入结果并递增的迭代器类型，例如指向输出数组的 `int*`。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `result` | 输出 | 输出范围的起点。每个输入元素写出一个结果，调用方需预留相应数量的位置。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `OutputIterator` | 返回输出范围中最后一个写入结果之后的位置。 |
| 原型2 | `OutputIterator` | 返回输出范围中最后一个写入结果之后的位置。 |

## 约束说明

- `[first, last)`须为有效的可读输入范围；从`result`起须能写入相同数量的结果。
- 首个输出为首个输入元素；其后按`当前项 - 前一项`或`binary_op(当前项, 前一项)`计算。
- 运算结果须可写入输出范围；自定义运算不得修改输入范围或使迭代器失效。允许`result == first`的原地计算。

## 调用示例

单核调用时，`out` 至少容纳 13 个 `int`。输入是三个 int，result 有三个可写位置。每组输出先记录返回指针前进的元素数 3，再记录三个结果。首元素原样复制。后续元素默认减去前一项，自定义加法则将相邻两项相加。输入和输出从同一位置开始时，后续差值仍取原数组的相邻项：1−3 和 −4−1。空区间返回传入的输出指针。预期依次写入 `[3, 2, 1, 1, 3, 2, 5, 7, 3, 3, -2, -5, 1]`。

```cpp
#include <asc/std/numeric>
#include <asc/std/functional>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_adjacent_difference(__gm__ int* out)
{
    int data[] = {2, 3, 4};
    int result[3] = {};
    int* end = s::adjacent_difference(data, data + 3, result);
    out[0] = end - result;
    out[1] = result[0];
    out[2] = result[1];
    out[3] = result[2];
    end = s::adjacent_difference(data, data + 3, result, s::plus<int>{});
    out[4] = end - result;
    out[5] = result[0];
    out[6] = result[1];
    out[7] = result[2];
    int same[] = {3, 1, -4};
    int* tail = s::adjacent_difference(same, same + 3, same);
    out[8] = tail - same;
    out[9] = same[0];
    out[10] = same[1];
    out[11] = same[2];
    out[12] = s::adjacent_difference(same, same, same) == same;
}
```

## 关联API

- [`asc::device_policy`](../../../runtime/execution_policies_and_status/asc_execution_policy_h/device_policy.md)：指定Stream、临时存储和执行要求的Device执行策略。
