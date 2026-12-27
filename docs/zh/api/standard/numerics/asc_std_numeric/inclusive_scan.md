# asc::std::inclusive_scan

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

依次合并输入元素，每次写出已经包含当前元素的累加值。默认做加法，也可以指定合并运算和初值。

本页说明顺序执行的重载。Device并行提交入口为[`asc::parallel::inclusive_scan`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_inclusive_scan.md)，其参数、状态返回和完成条件见对应页面。

标准语义参考：[cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class BinaryO> constexpr OutputIterator inclusive_scan(InputIterator first, InputIterator last, OutputIterator result, BinaryO binary_op);
} // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型2

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class T, class BinaryO> constexpr OutputIterator inclusive_scan(InputIterator first, InputIterator last, OutputIterator result, BinaryO binary_op, T init);
} // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型3

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator> constexpr OutputIterator inclusive_scan(InputIterator first, InputIterator last, OutputIterator result);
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
| `BinaryO` | 前缀归约的二元运算可调用对象类型：接受当前部分和与当前元素。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `result` | 输出 | 输出范围的起点。每个输入元素写出一个结果，调用方需预留相应数量的位置。 |
| `binary_op` | 输入 | 二元归约运算对象，按binary_op(当前累加值, 当前元素)生成包含当前项的前缀结果；省略该参数的重载使用`operator+`。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `OutputIterator` | 可写入结果并递增的迭代器类型，例如指向输出数组的 `int*`。 |
| `T` | 归约初值与前缀结果的类型。 |
| `BinaryO` | 前缀归约的二元运算可调用对象类型：接受当前部分和与当前元素。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `result` | 输出 | 输出范围的起点。每个输入元素写出一个结果，调用方需预留相应数量的位置。 |
| `binary_op` | 输入 | 二元归约运算对象，按binary_op(当前累加值, 当前元素)生成包含当前项的前缀结果；省略该参数的重载使用`operator+`。 |
| `init` | 输入 | 归约初值，作为首个输出之前的起始累加值，会计入每个输出元素。 |

### 原型3的参数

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
| 原型3 | `OutputIterator` | 返回输出范围中最后一个写入结果之后的位置。 |

## 约束说明

- `[first, last)`须为有效的可读输入范围；从`result`起须能写入相同数量的结果。
- 每个输出包含当前位置的输入；有初值时先合并`init`，无初值时以首个输入元素开始归约。
- 无初值时，标准要求对两个输入元素执行运算的结果可隐式转换为输入迭代器的值类型。有初值时，标准要求`binary_op(init, init)`、`binary_op(init, *first)`和`binary_op(*first, *first)`的结果均可隐式转换为`T`。
- 无论是否提供初值，默认加法和自定义运算都优先以左值传入累加值。若调用不成立或结果不能隐式转换为累加类型，则尝试以右值传入累加值。带初值时，ASC-STL仍支持要求累加值为右值的运算，这是已有的扩展。
- 选择重载时保留`*first`的值类别。若解引用产生代理对象的纯右值，运算可以按值接收该代理，无需复制或移动代理对象。
- 运算结果须可赋回累加类型；自定义运算不得修改输入范围或使迭代器失效。允许`result == first`的原地计算。

## 调用示例

### SIMT · 生成直方图累计计数

每个线程读取一组四个非负桶计数。默认重载计算包含当前桶的前缀和，因此最后一个输出等于本组样本总数。输入 [2, 0, 3, 1] 得到 [2, 2, 5, 6]。总数须能用 int 表示。

按一维网格启动至少 `count` 个线程。输入与输出使用独立缓冲区。每个线程在自己的区间内调用算法，不同记录之间可以并行。

```cpp
#include <asc/std/numeric>

__global__ void histogram_cdf(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* bins = input + 4 * i;
    asc::std::inclusive_scan(bins, bins + 4, output + 4 * i);
}
```

### SIMT · 跟踪带前段状态的累计峰值

每条记录先存是否有历史峰值（0/1）和历史值，然后是三个采样点。每线程用最大值函数扫描一段。新序列使用无初值重载。续段把上一段的峰值作为初值。输入 [0, 0, 3, 1, 5] 得 [3, 3, 5]，[1, 6, 3, 1, 5] 得 [6, 6, 6]。

按一维网格启动至少 `count` 个线程。输入与输出使用独立缓冲区。每个线程在自己的区间内调用算法，不同记录之间可以并行。

```cpp
#include <asc/std/numeric>

__global__ void running_peak(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* record = input + 5 * i;
    const int* samples = record + 2;
    int* result = output + 3 * i;
    auto maximum = [](int a, int b) { return a < b ? b : a; };
    if (record[0] != 0) {
        asc::std::inclusive_scan(samples, samples + 3, result, maximum, record[1]);
    } else {
        asc::std::inclusive_scan(samples, samples + 3, result, maximum);
    }
}
```

## 关联API

- [`asc::device_policy`](../../../runtime/execution_policies_and_status/asc_execution_policy_h/device_policy.md)：指定Stream、临时存储和执行要求的Device执行策略。
