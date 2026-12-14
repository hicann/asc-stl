# asc::std::ranges::zip_view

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

`zip_view<FirstView, SecondView>`同步遍历恰好两个底层视图，以两个元素引用组成的tuple表示当前元素；长度取两者较短者。

## 声明

```cpp
namespace asc::std::ranges {
template<class FirstView, class SecondView>
class zip_view;
}
```

## 约束说明

- 当前只支持恰好两个随机访问且有大小的范围；不支持任意个视图包。
- 解引用所得tuple逐项保留底层解引用类型：引用可向可写元素写回，值返回的变换则在相应tuple项中存值；借用存储的所有权不转移。
- 现代随机访问能力与传统迭代器类别分别保留；值返回的随机访问transform视图也可作为输入。默认构造的迭代器满足范围算法的哨兵要求，可将zip传给`ranges::transform`等算法。
- const迭代要求两侧可const遍历，且各自const迭代器类型与非const形式相同。
- 实际借用的底层存储须覆盖所有迭代访问。

## 调用示例

### SIMT 编程：按最短行长度累加滤波抽头

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 配对最多三个抽头，权重依次为 1、−1、2，输出点积。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 -6。

```cpp
#include <asc/std/ranges>
#include <asc/std/tuple>

namespace row_zip_view {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row samples(data, data + length);
    int weights[] = {1, -1, 2};
    Row taps(weights, weights + 3);
    asc::std::ranges::zip_view<Row, Row> view(samples, taps);
    int result = 0;
    auto it = view.begin();
    const auto stop = view.end();
    for (; it != stop; ++it) {
        result += asc::std::get<0>(*it) * asc::std::get<1>(*it);
    }
    return result;
}
}

__global__ void process_zip_view(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_zip_view::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
