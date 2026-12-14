# asc::std::exclusive_scan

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

从 `init` 开始累加。对每个输入元素，先写出当前累加值，再将该元素计入下一次输出。可用 `binary_op` 指定其他运算。

本页说明顺序执行的重载。Device并行提交入口为[`asc::parallel::exclusive_scan`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_exclusive_scan.md)，其参数、状态返回和完成条件见对应页面。

标准语义参考：[cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class T, class BinaryO> constexpr OutputIterator exclusive_scan(InputIterator first, InputIterator last, OutputIterator result, T init, BinaryO binary_op);
} // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型2

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class T> constexpr OutputIterator exclusive_scan(InputIterator first, InputIterator last, OutputIterator result, T init);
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
| `T` | 归约初值与前缀结果的类型。 |
| `BinaryO` | 前缀归约的二元运算可调用对象类型：接受当前累加值与当前元素。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `result` | 输出 | 输出范围的起点。每个输入元素写出一个结果，调用方需预留相应数量的位置。 |
| `init` | 输入 | 前缀归约的初始累加值；输出首元素即该值，其后每个输出由该值与前缀元素归约得到。 |
| `binary_op` | 输入 | 二元归约运算对象，按binary_op(当前累加值, 当前元素)生成排除当前项的前缀结果；省略该参数的重载使用`operator+`。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `OutputIterator` | 可写入结果并递增的迭代器类型，例如指向输出数组的 `int*`。 |
| `T` | 归约初值与前缀结果的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `result` | 输出 | 输出范围的起点。每个输入元素写出一个结果，调用方需预留相应数量的位置。 |
| `init` | 输入 | 前缀归约的初始累加值；输出首元素即该值，其后每个输出由该值与前缀元素归约得到。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `OutputIterator` | 返回输出范围中最后一个写入结果之后的位置。 |
| 原型2 | `OutputIterator` | 返回输出范围中最后一个写入结果之后的位置。 |

## 约束说明

- `[first, last)`须为有效的可读输入范围；从`result`起须能写入相同数量的结果。
- 非空范围的首个输出为`init`，之后的输出不包含当前位置的输入；运算结果须能构造或赋给累加类型`T`。
- 自定义运算不得修改输入范围或使迭代器失效；允许`result == first`的原地计算。

## 调用示例

### SIMT · 计算变长记录各字段的起始位置

每条记录包含一个起始偏移和三个非负字段长度。一个线程把起始偏移作为初值做独占前缀和，每个输出都是对应字段前面已占用的长度加起始偏移。输入 [10, 2, 0, 3] 得到 [10, 12, 12]。偏移及累计长度须能用 int 表示。

按一维网格启动至少 `count` 个线程。输入与输出使用独立缓冲区。每个线程在自己的区间内调用算法，不同记录之间可以并行。

```cpp
#include <asc/std/numeric>

__global__ void field_positions(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* record = input + 4 * i;
    asc::std::exclusive_scan(record + 1, record + 4, output + 3 * i, record[0]);
}
```

### SIMT · 计算列主序张量的步长

每组三个输入为三维张量的形状，且维度均为正。每线程用自定义乘法做独占扫描，初值 1 是第一维的元素步长。形状 [2, 3, 4] 得到步长 [1, 2, 6]。维度之积须能用 int 表示。

按一维网格启动至少 `count` 个线程。输入与输出使用独立缓冲区。每个线程在自己的区间内调用算法，不同记录之间可以并行。

```cpp
#include <asc/std/numeric>

__global__ void column_major_strides(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* shape = input + 3 * i;
    auto product = [](int stride, int dimension) { return stride * dimension; };
    asc::std::exclusive_scan(shape, shape + 3, output + 3 * i, 1, product);
}
```

## 关联API

- [`asc::device_policy`](../../../runtime/execution_policies_and_status/asc_execution_policy_h/device_policy.md)：指定Stream、临时存储和执行要求的Device执行策略。
