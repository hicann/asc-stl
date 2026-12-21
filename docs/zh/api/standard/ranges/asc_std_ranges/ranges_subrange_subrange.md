# asc::std::ranges::subrange::subrange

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

头文件路径为：`<asc/std/ranges>`。

`asc::std::ranges::subrange::subrange`按本页所列构造形态初始化`subrange`对象。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 函数原型

### 原型1

```cpp
subrange();
```

### 原型2

```cpp
template<class It> constexpr subrange(It first, Sent sentinel);
```

### 原型3

```cpp
template<class It> constexpr subrange(It first, Sent sentinel, make_unsigned_t<iter_difference_t<Iter>> last);
```

### 原型4

```cpp
template<class Range> constexpr subrange(Range&& base);
```

### 原型5

```cpp
template<class Range> constexpr subrange(Range&& base, make_unsigned_t<iter_difference_t<Iter>> first);
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `It` | 子范围使用的迭代器类型，须满足输入迭代器要求。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 子范围的起始迭代器或指针。 |
| `sentinel` | 输入 | 子范围的尾后哨兵，与first配对界定范围。 |

### 原型3的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `It` | 子范围使用的迭代器类型，须满足输入迭代器要求。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 子范围的起始迭代器或指针。 |
| `sentinel` | 输入 | 子范围的尾后哨兵，与first配对界定范围。 |
| `last` | 输入 | 范围内元素个数，类型为迭代器差值的无符号版本；须与实际长度一致，供size()免遍历使用。 |

### 原型4的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Range` | 输入范围或视图的类型；须满足所选原型的遍历要求。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `base` | 输入/输出 | 被截取的底层范围或视图；视图按值包装，左值容器按首尾迭代器截取。 |

### 原型5的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Range` | 输入范围或视图的类型；须满足所选原型的遍历要求。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `base` | 输入/输出 | 被截取的底层范围或视图；视图按值包装，左值容器按首尾迭代器截取。 |
| `first` | 输入 | 范围内元素个数，类型为迭代器差值的无符号版本；须与base范围实际长度一致，供size()免遍历使用。 |

## 返回值说明

无返回值。

## 约束说明

- 显式长度须与有效范围的距离相等。可以直接求差时，库断言检查长度提示与实际距离，读取长度时检查距离非负。
- 视图的元素访问与迭代不额外分配存储；底层范围的生命周期须覆盖所有借用视图的使用。

## 调用示例

### SIMT 编程：按有效长度读取子区间

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 按视图遍历顺序，从 1 开始给样本加权求和。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 -10。

```cpp
#include <asc/std/ranges>

namespace row_subrange_subrange {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::subrange<int*> view(data, data + length);
    int result = 0;
    int weight = 1;
    auto it = view.begin();
    const auto stop = view.end();
    for (; it != stop; ++it) {
        result += weight++ * *it;
    }
    return result;
}
}

__global__ void process_subrange_subrange(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_subrange_subrange::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
