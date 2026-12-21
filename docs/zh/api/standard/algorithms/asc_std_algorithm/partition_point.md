# asc::std::partition_point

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

`asc::std::partition_point`返回已分区范围的两组交界位置；在调用者所在执行主体内顺序执行。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

```cpp
namespace asc::std {
template <class ForwardIterator, class Predicate>
[[nodiscard]] constexpr ForwardIterator partition_point(ForwardIterator first, ForwardIterator last, Predicate pred);
}  // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `ForwardIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `Predicate` | 判断元素是否满足条件的可调用对象类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `pred` | 输入 | 用于判断元素是否满足条件的可调用对象。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `ForwardIterator` | 返回已分区范围的分界位置。 |

## 约束说明

- 输入须为有效且按要求分区的范围。开启库断言时，二分步骤会拒绝负距离。调用方仍须保证分区条件。
- 提供顺序执行且不进行动态内存分配的重载。

## 调用示例

### SIMT · 求已分组批次的有效长度

正工作量排在非正工作量前，返回首次不满足谓词的位置。一维网格每线程处理一行。输入行 `[3, 1, 0, -1], [1, 2, 3, 4]` 的结果为 `2, 4`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void row_partition_point(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    const auto it = asc::std::partition_point(row, row + 4, [](int x) { return x > 0; });
    output[i] = static_cast<int>(it - row);
}
```

## 关联API

- [本头文件的接口列表](asc_std_algorithm.md)
