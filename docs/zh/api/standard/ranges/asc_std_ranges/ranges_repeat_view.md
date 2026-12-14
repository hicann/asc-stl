# asc::std::ranges::repeat_view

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

`repeat_view<T, Bound>`保存一个T值，迭代器的每次解引用返回该值的const T&，次数由Bound决定。默认Bound为ptrdiff_t，默认次数为0。

## 声明

声明摘要保留公开默认实参；类型及成员操作仍须满足下述条件。

```cpp
namespace asc::std::ranges {
template<class T, class Bound = ptrdiff_t>
class repeat_view;
}
```

## 约束说明

- T须为无cv限定的对象类型且可移动构造；Bound须满足semiregular，并为有可用差值类型的整数类型或unreachable_sentinel_t。
- 有界次数须非负；显式值构造必须提供边界实参。
- views::repeat只提供接收值与边界的两个实参形式；单实参无界工厂未提供。
- 每次解引用借用视图内部保存的同一个值；视图须覆盖引用与迭代器使用期。

## 调用示例

### SIMT 编程：按有效行宽广播增益

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 按视图遍历顺序，从 1 开始给样本加权求和。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 12。

```cpp
#include <asc/std/ranges>

namespace row_repeat_view {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::repeat_view<int, int> view(data[0], static_cast<int>(length));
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

__global__ void process_repeat_view(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_repeat_view::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
