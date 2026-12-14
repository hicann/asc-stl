# asc::std::ranges::iota_view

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

`iota_view<Value, Bound>`按值保存起点和边界，以递增当前计数值生成序列；不借用用于构造起点的局部标量。默认边界为unreachable_sentinel_t，不自动生成有限长度。

## 声明

声明摘要保留公开默认实参；类型及成员操作仍须满足下述条件。

```cpp
namespace asc::std::ranges {
template<class Value, class Bound = unreachable_sentinel_t>
class iota_view;
}
```

## 约束说明

- Value必须支持所用的递增、比较和迭代运算；整数Value提供随机访问计数。
- 有界遍历须能安全到达结束条件，不得令计数运算溢出。
- 默认Bound不可达；对这种无界范围不能执行要求有限长度的完整遍历或size查询。

## 调用示例

### SIMT 编程：生成行内索引以计算一阶矩

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 按视图遍历顺序，从 1 开始给样本加权求和。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 -10。

```cpp
#include <asc/std/ranges>

namespace row_iota_view {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::iota_view<int, int> view(0, static_cast<int>(length));
    int result = 0;
    auto it = view.begin();
    const auto stop = view.end();
    for (; it != stop; ++it) {
        result += (*it + 1) * data[*it];
    }
    return result;
}
}

__global__ void process_iota_view(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_iota_view::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
