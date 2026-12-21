# asc::std::ranges::repeat_view::iterator::`operator+`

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

`repeat_view::iterator::operator+`：差值与迭代器的加法（对称形式）。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 函数原型

所属迭代器类型通过`decltype(view.begin())`取得；下面在其类内上下文中使用iterator和difference_type作声明摘要。标有friend的是隐藏友元，使用运算符表达式调用。

### 原型1

```cpp
friend constexpr iterator operator+(iterator iter, difference_type value);
```

### 原型2

```cpp
friend constexpr iterator operator+(difference_type value, iterator iter);
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `iter` | 输入 | 源迭代器，按值接收。 |
| `value` | 输入 | 有符号位置距离；负值表示反方向移动。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 有符号位置距离。 |
| `iter` | 输入 | 源迭代器，按值接收。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `iterator` | 返回向前偏移value后的迭代器，不改变传入的原迭代器。 |
| 原型2 | `iterator` | 对称的距离加迭代器形式。 |

## 约束说明

- 对有界重复视图，位移不得越过起点。开启库断言时会在更新位置前检查该下界，包括无符号边界。
- 迭代器须关联同一重复序列；所有算术结果须可由difference_type及实际位置类型表示。
- 有界序列的位置不得移到0之前；访问时还须位于结束位置之前。递减不得越过序列起点。
- 迭代器保存指向view中被重复值的指针；该view及保存值须覆盖迭代器使用期。

## 调用示例

### SIMT 编程：按有效行宽广播增益

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 以迭代器定位广播块中的有效位置，空块写 0。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 2。

```cpp
#include <asc/std/ranges>

namespace row_repeat_view_iterator_operator_plus {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::repeat_view<int, int> view(data[0], static_cast<int>(length));
    if (view.begin() == view.end()) {
        return 0;
    }
    auto current = view.begin();
    const auto finish = view.end();
    current = current + (length - 1);
    return *current;
}
}

__global__ void process_repeat_view_iterator_operator_plus(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_repeat_view_iterator_operator_plus::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
