# asc::std::binary_search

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

`asc::std::binary_search`在已排序范围中判断是否存在与目标等价的元素；在调用者所在执行主体内顺序执行。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template <class ForwardIterator, class T, class Compare>
[[nodiscard]] constexpr bool binary_search(
    ForwardIterator first, ForwardIterator last, const T& value, Compare compare);
}  // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
template <class ForwardIterator, class T>
[[nodiscard]] constexpr bool binary_search(ForwardIterator first, ForwardIterator last, const T& value);
}  // namespace asc::std
```

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `ForwardIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `T` | 待查找值的类型，须能作为compare的实参与元素比较。 |
| `Compare` | 比较器类型；调用形式为compare(a, b)，返回bool且满足严格弱序。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 已排序输入范围的起始迭代器或指针。 |
| `last` | 输入 | 已排序输入范围的结束位置，不包含该位置。 |
| `value` | 输入 | 待查找的值；判断范围内是否存在与该值等价的元素。 |
| `compare` | 输入 | 比较器，按调用形式compare(a, b)返回bool，true表示a排在b前；须满足严格弱序，与范围排序规则一致。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `ForwardIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `T` | 输入范围元素或参与运算的值类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 已排序输入范围的起始迭代器或指针。 |
| `last` | 输入 | 已排序输入范围的结束位置，不包含该位置。 |
| `value` | 输入 | 待查找的值；判断范围内是否存在与该值等价的元素。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `bool` | 条件成立时返回`true`，否则返回`false`。 |
| 原型2 | `bool` | 条件成立时返回`true`，否则返回`false`。 |

## 约束说明

- 输入须为有效且按要求分区的范围。开启库断言时，二分步骤会拒绝负距离。调用方仍须保证分区条件。
- 提供顺序执行且不进行动态内存分配的重载。

## 调用示例

### SIMT · 查询有序标签字典

每行字典已排序，查询标签 5 是否存在。一维网格每线程处理一行。输入行 `[1, 3, 5, 5], [1, 2, 4, 6]` 的结果为 `1, 0`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void row_binary_search(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    output[i] = asc::std::binary_search(row, row + 4, 5);
}
```

## 关联API

- [本头文件的接口列表](asc_std_algorithm.md)
