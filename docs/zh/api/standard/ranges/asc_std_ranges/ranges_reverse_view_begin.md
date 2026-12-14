# asc::std::ranges::reverse_view::begin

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

`asc::std::ranges::reverse_view::begin`返回指向首元素的迭代器。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 函数原型

所属类型：[`reverse_view`](ranges_reverse_view.md)。以下是按参与条件列出的声明摘要；保留供调用使用的模板默认值，省略仅供SFINAE的实现选择参数。涉及私有返回类型时用auto摘要表示，不承诺可直接命名该类型。两个非const模板具有互斥的common_range条件。

### 原型1

```cpp
template<class View2 = View>
constexpr reverse_iterator<iterator_t<View2>> begin();
```

参与条件：`((!common_range<View2>))`。

### 原型2

```cpp
template<class View2 = View>
constexpr reverse_iterator<iterator_t<View2>> begin();
```

参与条件：`(common_range<View2>)`。

### 原型3

```cpp
template<class View2 = View>
constexpr auto begin() const;
```

参与条件：`(common_range<const View2>)`。

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `View2` | 用于延迟检查成员的所属类型或种类，默认值见原型；一般调用无需显式指定。 |

无函数参数。

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `View2` | 用于延迟检查成员的所属类型或种类，默认值见原型；一般调用无需显式指定。 |

无函数参数。

### 原型3的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `View2` | 用于延迟检查成员的所属类型或种类，默认值见原型；一般调用无需显式指定。 |

无函数参数。

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `reverse_iterator<iterator_t<View2>>` | 返回起始迭代器；私有迭代器类型以auto表示，由所属视图定义其解引用和移动行为。 |
| 原型2 | `reverse_iterator<iterator_t<View2>>` | 返回起始迭代器；私有迭代器类型以auto表示，由所属视图定义其解引用和移动行为。 |
| 原型3 | `auto` | 返回起始迭代器；私有迭代器类型以auto表示，由所属视图定义其解引用和移动行为。 |

## 约束说明

- 每种形式的参与条件见原型；无实参查询一般直接调用，不需要指定模板选择类型。
- 返回的迭代器、指针或引用以及借用范围不得超过其实际依赖的视图对象和元素存储的有效期。

## 调用示例

### SIMT 编程：反向归约时序采样

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 按视图遍历顺序，从 1 开始给样本加权求和。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 2。

```cpp
#include <asc/std/ranges>

namespace row_reverse_view_begin {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row row(data, data + length);
    asc::std::ranges::reverse_view<Row> view(row);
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

__global__ void process_reverse_view_begin(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_reverse_view_begin::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [`asc::std::ranges::reverse_view`](ranges_reverse_view.md)
- [本头文件的接口列表](asc_std_ranges.md)
