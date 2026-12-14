# asc::std::ranges::single_view::single_view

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

`asc::std::ranges::single_view::single_view`按本页所列构造形态初始化`single_view`对象。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 函数原型

所属类型：[`single_view`](ranges_single_view.md)。以下按当前实现列声明摘要；省略仅供SFINAE的选择参数，保留供调用使用的类型默认值。默认构造形式均有逐项参与条件，不能据此假定所有特化都可默认构造。

### 原型1

```cpp
constexpr single_view();
```

仅当T满足default_initializable时参与。

### 原型2

```cpp
template<class T2 = T>
constexpr explicit single_view(const T2& value) noexcept(is_nothrow_copy_constructible_v<T2>);
```

T2须可复制构造，且其remove_cvref_t不能为本single_view特化。

### 原型3

```cpp
constexpr explicit single_view(T&& value) noexcept(is_nothrow_move_constructible_v<T>);
```

显式移动保存单个值。

### 原型4

```cpp
template<class... Args>
constexpr explicit single_view(in_place_t tag, Args&&... args)
    noexcept(is_nothrow_constructible_v<T, Args...>);
```

仅当T可由Args...构造时参与。

## 参数说明

### 原型1的参数

无函数参数。

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T2` | 复制构造来源值类型，默认为T。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 复制保存的单个值；不会借用此实参。 |

### 原型3的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 移动保存的单个值；来源对象状态依T的移动规则。 |

### 原型4的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Args` | 原位构造所保存值的转发实参类型包。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `tag` | 输入 | 原位构造标记in_place。 |
| `args` | 输入 | 按原值类别转发给所保存T的构造实参。 |

## 返回值说明

无返回值。

## 约束说明

- 每种形式须满足其原型所列参与条件；实际保存的范围或值还须满足所属视图的类型要求。
- 视图按值保存元素。复制同一特化的视图时，使用该特化的复制构造函数。
- 以noexcept标注的形式须遵守实际成员操作不抛出异常的要求；具体异常规格见各原型。

## 调用示例

### SIMT 编程：为单通道偏置建立范围

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 固定宽度的偏置/拥有视图读取已初始化的物理槽。 按视图遍历顺序，从 1 开始给样本加权求和。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 2。

```cpp
#include <asc/std/ranges>

namespace row_single_view_single_view {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::single_view<int> view(data[0]);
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

__global__ void process_single_view_single_view(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_single_view_single_view::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
