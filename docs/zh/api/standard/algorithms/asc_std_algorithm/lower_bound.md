# asc::std::lower_bound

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

`asc::std::lower_bound`在已排序范围中寻找不小于目标的首个位置；在调用者所在执行主体内顺序执行。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template <class ForwardIterator, class T, class Compare>
[[nodiscard]] constexpr ForwardIterator lower_bound(
    ForwardIterator first, ForwardIterator last, const T& value, Compare comp);
}  // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
template <class ForwardIterator, class T>
[[nodiscard]] constexpr ForwardIterator lower_bound(ForwardIterator first, ForwardIterator last, const T& value);
}  // namespace asc::std
```

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `ForwardIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `T` | 待查找分界值的类型，须能作为comp的实参与元素比较。 |
| `Compare` | 比较器类型；调用形式为comp(elem, value)，返回bool且满足严格弱序。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 已排序输入范围的起始迭代器或指针。 |
| `last` | 输入 | 已排序输入范围的结束位置，不包含该位置。 |
| `value` | 输入 | 待查找的分界值；查找首个不满足comp(elem, value)的元素位置。 |
| `comp` | 输入 | 比较器，按调用形式comp(elem, value)返回bool，true表示elem排在value前；须满足严格弱序，与范围排序规则一致。 |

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
| `value` | 输入 | 待查找的分界值；查找首个不小于该值（不满足elem < value）的元素位置。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `ForwardIterator` | 返回首个 `comp(element, value)` 为假的位置；所有元素均满足该表达式时返回 `last`。 |
| 原型2 | `ForwardIterator` | 返回首个 `element < value` 为假的位置；所有元素均满足该表达式时返回 `last`。 |

返回的边界是插入位置，不代表查找命中。例如在 `{2, 2, 5}` 中查询 `4`，返回的是 `5` 的位置。
需要同时获得候选区间及其数量时，可以使用 [`equal_range`](equal_range.md)。

## 约束说明

- 输入须为有效且按要求分区的范围。开启库断言时，二分步骤会拒绝负距离。调用方仍须保证分区条件。
- 提供顺序执行且不进行动态内存分配的重载。

- 支持普通迭代器以及 Device 的 GM／UB 对象指针；返回迭代器或指针保留输入的地址空间。
- Device 原生指针范围长度不超过 `2147483647` 时使用按区间收敛的 32 位内部索引循环，不依赖标量位计数内建；更大范围和非指针迭代器使用通用实现，公共类型及比较规则不变。

## 调用示例

### SIMT · 在有序桶边界中定位下界

输入行升序排列，返回第一个不小于阈值 5 的下标。一维网格每线程处理一行。输入行 `[1, 5, 5, 8], [1, 2, 3, 4]` 的结果为 `1, 4`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void row_lower_bound(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    const auto it = asc::std::lower_bound(row, row + 4, 5);
    output[i] = static_cast<int>(it - row);
}
```

## 关联API

- [本头文件的接口列表](asc_std_algorithm.md)
