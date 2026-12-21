# asc::std::partial_sort_copy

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

`asc::std::partial_sort_copy`把输入中的最小元素有序复制到有界输出范围；在调用者所在执行主体内顺序执行。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template <class InputIterator, class RandomAccessIterator, class Compare>
constexpr RandomAccessIterator partial_sort_copy(InputIterator first, InputIterator last,
    RandomAccessIterator result_first, RandomAccessIterator result_last, Compare compare);
}  // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
template <class InputIterator, class RandomAccessIterator>
constexpr RandomAccessIterator partial_sort_copy(
    InputIterator first, InputIterator last, RandomAccessIterator result_first, RandomAccessIterator result_last);
}  // namespace asc::std
```

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 读取输入范围元素的迭代器类型；须满足原型要求的遍历能力。 |
| `RandomAccessIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `Compare` | 定义元素先后顺序的比较对象类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `result_first` | 输出 | 输出范围的起始迭代器；结果写入该位置起的范围。 |
| `result_last` | 输出 | 输出范围的结束位置（排他）；与result_first共同限定容量。 |
| `compare` | 输入 | 用于确定元素顺序的比较对象。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 读取输入范围元素的迭代器类型；须满足原型要求的遍历能力。 |
| `RandomAccessIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `result_first` | 输出 | 输出范围的起始迭代器；结果写入该位置起的范围。 |
| `result_last` | 输出 | 输出范围的结束位置（排他）；与result_first共同限定容量。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `RandomAccessIterator` | 返回输出范围中最后一个写入元素之后的位置。 |
| 原型2 | `RandomAccessIterator` | 返回输出范围中最后一个写入元素之后的位置。 |

## 约束说明

- 输出范围允许为空。开启库断言时检查输出末端不在起点之前。返回值指向实际写入部分之后。
- 提供顺序执行且不进行动态内存分配的重载。

## 调用示例

### SIMT · 导出代价最低的两个候选

对四个代价选最小的两项，按递增顺序写到前两槽，另两槽为 -1。一维网格每线程处理一行。输入行 `[9, 2, 6, 1], [0, 3, 0, 4]` 的结果为 `[1, 2, -1, -1], [0, 0, -1, -1]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void stage_partial_sort_copy(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int* dest = output + 4 * i;
    asc::std::partial_sort_copy(row, row + 4, dest, dest + 2);
    dest[2] = dest[3] = -1;
}
```

## 关联API

- [本头文件的接口列表](asc_std_algorithm.md)
