# asc::std::partial_sum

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

先写出第一个元素，再把后续元素依次加到当前值上，每加一次写出一个结果。传入 `binary_op` 可将加法换为其他运算。

标准语义参考：[cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class BinaryOperation> constexpr OutputIterator partial_sum(InputIterator first, InputIterator last, OutputIterator result, BinaryOperation binary_op);
} // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator> constexpr OutputIterator partial_sum(InputIterator first, InputIterator last, OutputIterator result);
} // namespace asc::std
```

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `OutputIterator` | 可写入结果并递增的迭代器类型，例如指向输出数组的 `int*`。 |
| `BinaryOperation` | 前缀归约的二元运算可调用对象类型：接受当前部分和与当前元素，返回新的部分和。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `result` | 输出 | 输出范围的起点。每个输入元素写出一个结果，调用方需预留相应数量的位置。 |
| `binary_op` | 输入 | 二元归约运算对象，按binary_op(当前部分和, 当前元素)生成前缀结果；省略该参数的重载使用`operator+`。 |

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
- 首个输出为首个输入元素，其后依次使用`operator+`或`binary_op`合并当前累计值和输入元素。
- 运算结果须能赋给输入元素的值类型；运算不得修改输入范围或使迭代器失效。允许`result == first`的原地计算。

## 调用示例

### SIMT · 还原差分编码的采样行

每行存放一个初始采样和三个相邻差值。每线程按顺序累加，还原四个采样值。输入 [10, 2, -1, 4] 得到 [10, 12, 11, 15]。所有中间和须能用 int 表示。

按一维网格启动至少 `count` 个线程。输入与输出使用独立缓冲区。每个线程在自己的区间内调用算法，不同记录之间可以并行。

```cpp
#include <asc/std/numeric>

__global__ void decode_deltas(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* deltas = input + 4 * i;
    asc::std::partial_sum(deltas, deltas + 4, output + 4 * i);
}
```

### SIMT · 累计各阶段已启用的通道

每组含三个阶段新启用通道的位图。每个线程用自定义按位或运算输出截至各阶段的活动通道。输入 [1, 4, 2] 得到 [1, 5, 7]。

按一维网格启动至少 `count` 个线程。输入与输出使用独立缓冲区。每个线程在自己的区间内调用算法，不同记录之间可以并行。

```cpp
#include <asc/std/numeric>

__global__ void active_channels(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned* masks = input + 3 * i;
    auto merge = [](unsigned a, unsigned b) { return a | b; };
    asc::std::partial_sum(masks, masks + 3, output + 3 * i, merge);
}
```

## 关联API

- [本头文件的接口列表](asc_std_numeric.md)
