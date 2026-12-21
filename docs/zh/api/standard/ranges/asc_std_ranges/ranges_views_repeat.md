# asc::std::ranges::views::repeat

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

`asc::std::ranges::views::repeat`重复呈现给定值。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 声明

该名称是公开的常量函数对象；对象的实现类型不构成接口承诺。以下为调用形式，省略的可选参数以各原型约束为准。

```cpp
// asc::std::ranges::views 类内的声明节选；模板形参和其他成员由所属类提供。
repeat(value, bound);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 用于构造视图或填充范围的值。 |
| `bound` | 输入 | 重复次数或 `asc::std::unreachable_sentinel`。 |

## 返回值说明

返回在指定界限内重复给定值的视图。

| 调用形式 | 返回类型 |
| --- | --- |
| 值与界限 | `repeat_view<remove_cvref_t<T>, remove_cvref_t<Bound>>` |

## 约束说明

- 即使边界为无符号整数，迭代器之差也使用有符号的 `difference_type`。计算的距离须能由该类型表示。
- 整数次数须非负，零次产生空视图。开启库断言时检查有符号次数的下界。
- Host、AI Core SIMD编程 和AI Core SIMT编程。
- 必须显式传入第二个参数。传入不可达哨兵时没有有限终点，可用 `views::take` 截取有限序列。

## 调用示例

### SIMT 编程：按有效行宽广播增益

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 按视图遍历顺序，从 1 开始给样本加权求和。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 12。

```cpp
#include <asc/std/ranges>

namespace row_views_repeat {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    auto view = asc::std::ranges::views::repeat(data[0], static_cast<int>(length));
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

__global__ void process_views_repeat(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_views_repeat::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
