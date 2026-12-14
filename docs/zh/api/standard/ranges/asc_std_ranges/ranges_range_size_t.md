# asc::std::ranges::range_size_t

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

`asc::std::ranges::range_size_t`按名称所指的范围或迭代器属性计算结果类型。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 声明

以下用公开CPO与类型特征表达类型结果的声明摘要；R须满足range，range_size_t还须满足sized_range。

```cpp
namespace asc::std::ranges {
template<class R>
using range_size_t = decltype(::asc::std::ranges::size(::asc::std::declval<R&>()));
}
```

## 约束说明

- 这是对范围左值访问所得类型的编译期查询；它不调用运行时遍历，也不延长范围或元素的生命周期。
- `R`须满足`range`；大小类型查询还要求`ranges::size`有效。

## 调用示例

### SIMT 编程：按范围的关联类型读取样本

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 取最后一个有效样本，空行写 0。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 -4。

```cpp
#include <asc/std/ranges>

namespace row_range_size_t {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row view(data, data + length);
    const asc::std::ranges::range_size_t<Row> width = static_cast<asc::std::ranges::range_size_t<Row>>(length);
    return width == 0 ? 0 : data[width - 1];
}
}

__global__ void process_range_size_t(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_range_size_t::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
