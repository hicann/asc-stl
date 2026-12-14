# asc::std::ranges::view_interface::`operator[]`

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

`asc::std::ranges::view_interface::operator[]`在调用方保证索引有效时访问指定元素。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 函数原型

所属类型：[`view_interface`](ranges_view_interface.md)。以下是按参与条件列出的声明摘要；保留供调用使用的模板默认值，省略仅供SFINAE的实现选择参数。涉及私有返回类型时用auto摘要表示，不承诺可直接命名该类型。

### 原型1

```cpp
template<class RARange = Derived>
constexpr decltype(auto) operator[](range_difference_t<RARange> index);
```

`RARange`须有随机访问迭代器。

### 原型2

```cpp
template<class RARange = const Derived>
constexpr decltype(auto) operator[](range_difference_t<RARange> index) const;
```

`RARange`须有随机访问迭代器。

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `RARange` | 用于延迟检查成员的所属类型或种类，默认值见原型；一般调用无需显式指定。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `index` | 输入 | 从范围起点计的随机访问偏移；须非负且小于当前元素数。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `RARange` | 用于延迟检查成员的所属类型或种类，默认值见原型；一般调用无需显式指定。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `index` | 输入 | 从范围起点计的随机访问偏移；须非负且小于当前元素数。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `decltype(auto)` | 返回指定偏移处元素的解引用结果，保留值类别。 |
| 原型2 | `decltype(auto)` | 返回指定偏移处元素的解引用结果，保留值类别。 |

## 约束说明

- 每种形式的参与条件见原型；无实参查询一般直接调用，不需要指定模板选择类型。
- 返回的迭代器、指针或引用以及借用范围不得超过其实际依赖的视图对象和元素存储的有效期。
- index须处于范围的有效下标内；本接口不进行动态边界保护。

## 调用示例

### SIMT 编程：为借用的采样窗口提供视图接口

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 取所选视图的首样本，视图为空时写 0。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 2。

```cpp
#include <asc/std/ranges>

namespace row_view_interface_operator_subscript {
struct Row : asc::std::ranges::view_interface<Row> {
    int* start;
    int* finish;
    CANN_ASC_STL_API Row(int* a, int* b) : start(a), finish(b) {}
    CANN_ASC_STL_API int* begin() const { return start; }
    CANN_ASC_STL_API int* end() const { return finish; }
};

CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    Row view(data, data + length);
    return view.empty() ? 0 : view[0];
}
}

__global__ void process_view_interface_operator_subscript(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_view_interface_operator_subscript::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [`asc::std::ranges::view_interface`](ranges_view_interface.md)
- [本头文件的接口列表](asc_std_ranges.md)
