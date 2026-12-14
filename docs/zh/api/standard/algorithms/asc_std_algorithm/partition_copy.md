# asc::std::partition_copy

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

头文件路径为：`<asc/std/algorithm>`。

`asc::std::partition_copy`按谓词把元素分别复制到两个输出范围；在调用者所在执行主体内顺序执行。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template <class InputIterator, class OutputIterator1, class OutputIterator2, class Predicate>
constexpr pair<OutputIterator1, OutputIterator2> partition_copy(
    InputIterator first, InputIterator last, OutputIterator1 out_true, OutputIterator2 out_false, Predicate pred);
}  // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 读取输入范围元素的迭代器类型；须满足原型要求的遍历能力。 |
| `OutputIterator1` | 写入结果范围的迭代器类型；目标存储须有足够容量。 |
| `OutputIterator2` | 写入结果范围的迭代器类型；目标存储须有足够容量。 |
| `Predicate` | 判断元素是否满足条件的可调用对象类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `out_true` | 输出 | 写入结果的输出迭代器之一；谓词返回true的元素复制到该范围，容量须足以容纳对应元素。 |
| `out_false` | 输出 | 写入结果的输出迭代器之一；谓词返回false的元素复制到该范围，容量须足以容纳对应元素。 |
| `pred` | 输入 | 一元谓词，按调用形式pred(elem)返回bool，决定元素复制到哪个输出范围。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `pair<OutputIterator1, OutputIterator2>` | 返回两个输出范围中已写入部分各自的结束位置。 |

## 约束说明

- 使用C++17。
- 提供顺序执行且不进行动态内存分配的重载。

## 调用示例

### SIMT · 统计通过和未通过的候选

正工作量和等待项写入两个互不重叠的 GM 输出段，每段四槽。未占用槽填 -1，最后两项由返回的结束位置计算各段实际数量。一维网格每线程处理一行。输入行 `[1, 0, 0, 2], [4, 3, 2, 1]` 的结果为 `[1, 2, -1, -1, 0, 0, -1, -1, 2, 2], [4, 3, 2, 1, -1, -1, -1, -1, 4, 0]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void process_partition_copy(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int* yes = output + 10 * i;
    int* no = yes + 4;
    asc::std::fill_n(yes, 8, -1);
    const auto ends =
        asc::std::partition_copy(row, row + 4, yes, no, [](int x) { return x > 0; });
    yes[8] = static_cast<int>(ends.first - yes);
    yes[9] = static_cast<int>(ends.second - no);
}
```

## 关联API

- [`asc::parallel::partition_copy`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_partition_copy.md)：使用执行策略提交异步设备操作。
