# asc::std::transform_exclusive_scan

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

先写出初值。之后的每一项都由之前各元素经 `u` 变换后的值与初值通过 `b` 依次合并得到。当前元素的变换结果从下一项输出起才计入。

本页说明顺序执行的重载。Device并行提交入口为[`asc::parallel::transform_exclusive_scan`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_transform_exclusive_scan.md)，其参数、状态返回和完成条件见对应页面。

标准语义参考：[cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class T, class BinaryO, class UnaryO> constexpr OutputIterator transform_exclusive_scan(InputIterator first, InputIterator last, OutputIterator result, T init, BinaryO b, UnaryO u);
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
| `BinaryO` | 前缀归约的二元运算可调用对象类型：接受当前累加值与变换后的元素。 |
| `UnaryO` | 一元变换可调用对象类型：对每个输入元素先变换再归约。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `result` | 输出 | 输出范围的起点。每个输入元素写出一个结果，调用方需预留相应数量的位置。 |
| `init` | 输入 | 前缀归约的初始累加值；作为输出范围首个元素，不并入当前项的变换结果。 |
| `b` | 输入 | 二元归约运算对象，把`u`变换后的当前元素并入累加值。 |
| `u` | 输入 | 一元变换运算对象，先作用于每个输入元素，再参与归约。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `OutputIterator` | 返回输出范围中最后一个写入结果之后的位置。 |

## 约束说明

- `[first, last)`须为有效的可读输入范围；从`result`起须能写入相同数量的结果。
- 先调用一元操作变换输入，再调用二元操作归约；非空范围首个输出为`init`，各输出不包含当前位置的变换结果。
- 归约结果须可赋回`T`；运算不得修改输入范围或使迭代器失效。允许`result == first`的原地计算。

## 调用示例

### SIMT · 为保留元素分配局部下标

一个线程处理四个候选分数，正分数需要保留。一元运算把正数转为 1，其余转为 0。独占扫描为每个位置给出此前已保留的元素数。后续散写只对正数使用该下标。输入 [-1, 4, 2, 0] 时输出 [0, 0, 1, 2]，两个正数的目标位置是 0 和 1。

按一维网格启动至少 `count` 个线程。输入与输出使用独立缓冲区。每个线程在自己的区间内调用算法，不同记录之间可以并行。

```cpp
#include <asc/std/numeric>

__global__ void positive_slots(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* scores = input + 4 * i;
    auto add = [](int a, int b) { return a + b; };
    auto keep = [](int score) { return score > 0 ? 1 : 0; };
    asc::std::transform_exclusive_scan(scores, scores + 4, output + 4 * i, 0, add, keep);
}
```

## 关联API

- [`asc::device_policy`](../../../runtime/execution_policies_and_status/asc_execution_policy_h/device_policy.md)：指定Stream、临时存储和执行要求的Device执行策略。
