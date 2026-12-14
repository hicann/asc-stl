# asc::std::ranges::zip_view::size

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

`asc::std::ranges::zip_view::size`返回当前对象包含的元素数量。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 函数原型

所属类型：[`asc::std::ranges::zip_view`](ranges_zip_view.md)。以下为类内声明，`first_`与`second_`表示两个底层视图。

```cpp
constexpr asc::std::size_t size()
    noexcept(noexcept(asc::std::ranges::size(asc::std::declval<FirstView&>())) &&
        noexcept(asc::std::ranges::size(asc::std::declval<SecondView&>())));
```

```cpp
constexpr asc::std::size_t size() const
    noexcept(noexcept(asc::std::ranges::size(asc::std::declval<const FirstView&>())) &&
        noexcept(asc::std::ranges::size(asc::std::declval<const SecondView&>())));
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `asc::std::size_t` | 两个底层视图大小的较小值，即可组成的元素对数量。 |

## 约束说明

- 两个底层视图须支持`asc::std::ranges::size`；`const`重载还要求对常量底层视图求大小的表达式有效。
- 当前`zip_view`组合两个支持随机访问和大小查询的视图；它借用的底层元素存储须保持有效。
- 本成员不遍历元素；当两个底层大小查询均不抛出异常时，本成员也不抛出异常。

## 调用示例

### SIMT 编程：按最短行长度累加滤波抽头

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 配对最多三个抽头，权重依次为 1、−1、2，输出点积。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 -6。

```cpp
#include <asc/std/ranges>
#include <asc/std/tuple>

namespace row_zip_view_size {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row samples(data, data + length);
    int weights[] = {1, -1, 2};
    Row taps(weights, weights + 3);
    asc::std::ranges::zip_view<Row, Row> view(samples, taps);
    const auto count = view.size();
    int sum = 0;
    auto it = view.begin();
    for (decltype(view.size()) j = 0; j < count; ++j, ++it) {
        auto pair = *it;
        sum += asc::std::get<0>(pair) * asc::std::get<1>(pair);
    }
    return sum;
}
}

__global__ void process_zip_view_size(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_zip_view_size::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [`asc::std::ranges::zip_view`](ranges_zip_view.md)
- [本头文件的接口列表](asc_std_ranges.md)
