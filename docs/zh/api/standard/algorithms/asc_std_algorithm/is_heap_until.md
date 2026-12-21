# asc::std::is_heap_until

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

`asc::std::is_heap_until`返回范围中不再满足堆顺序的首个位置；在调用者所在执行主体内顺序执行。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template <class RandomAccessIterator, class Compare>
[[nodiscard]] constexpr RandomAccessIterator is_heap_until(
    RandomAccessIterator first, RandomAccessIterator last, Compare comp);
}  // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型2

```cpp
namespace asc::std {
template <class RandomAccessIterator>
[[nodiscard]] constexpr RandomAccessIterator is_heap_until(RandomAccessIterator first, RandomAccessIterator last);
}  // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `RandomAccessIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `Compare` | 定义元素先后顺序的比较对象类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `comp` | 输入 | 用于确定元素顺序的比较对象。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `RandomAccessIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `RandomAccessIterator` | 返回首个破坏堆顺序的元素位置；全部满足时返回末尾。 |
| 原型2 | `RandomAccessIterator` | 返回首个破坏堆顺序的元素位置；全部满足时返回末尾。 |

## 约束说明

- 两个端点须属于同一序列。开启库断言时检查 `last - first >= 0`，允许空区间。
- 使用C++17。
- 提供顺序执行且不进行动态内存分配的重载。

## 调用示例

### SIMT · 定位优先队列的首个违规节点

每行按层存储最大堆，输出满足堆约束的前缀长度。一维网格每线程处理一行。输入行 `[7, 3, 8, 1], [8, 4, 6, 2]` 的结果为 `2, 4`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void row_is_heap_until(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    const auto it = asc::std::is_heap_until(row, row + 4);
    output[i] = static_cast<int>(it - row);
}
```

## 关联API

- [`asc::parallel::is_heap_until`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_is_heap_until.md)：使用执行策略提交异步设备操作。
