# asc::std::ranges::views::common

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

`asc::std::ranges::views::common`使范围使用相同类型的迭代器和结束位置。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 声明

该公开名称为常量可调用对象，不是自由函数；其实现类不属于公开契约。以下仅查询对象类型，object_type是示例名称。调用形式见参数说明及示例。

```cpp
using object_type = decltype(asc::std::ranges::views::common);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `range` | 输入 | 待访问或变换的输入范围；借用结果受其生命周期约束。 |

## 返回值说明

输入已满足common_range时直接返回views::all(range)的类型；其它输入返回`common_view<views::all_t<Range>>`，将不同迭代器/哨兵统一为common_iterator。

精确结果类型可用`decltype(asc::std::ranges::views::common(输入))`在对应输入类型上查询；不能统一写成一个包装view类型。

## 约束说明

- 输入及返回对象须满足所选择分支的范围、迭代器和构造条件；返回类型按上述条件选择。
- 视图沿用原范围的持有方式，借用的元素存储须覆盖实际访问期。

## 调用示例

### SIMT 编程：归约以计数哨兵结束的采样行

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 按视图遍历顺序，从 1 开始给样本加权求和。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 -10。

```cpp
#include <asc/std/ranges>
#include <asc/std/iterator>

namespace row_views_common {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Counted = asc::std::counted_iterator<int*>;
    using CountedRow = asc::std::ranges::subrange<Counted, asc::std::default_sentinel_t>;
    CountedRow row(Counted(data, length), asc::std::default_sentinel_t{});
    auto view = asc::std::ranges::views::common(row);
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

__global__ void process_views_common(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_views_common::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
