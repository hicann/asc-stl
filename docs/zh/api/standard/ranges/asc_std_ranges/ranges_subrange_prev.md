# asc::std::ranges::subrange::prev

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

`asc::std::ranges::subrange::prev`返回起点向后移动后的新子范围。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 函数原型

所属类型：[`subrange`](ranges_subrange.md)。以下省略SFINAE选择参数。next的const左值形式要求`forward_iterator<It>`；prev要求`bidirectional_iterator<It>`；It默认为Iter。距离类型为实现平台的ptrdiff_t。

### 原型1

```cpp
template<class It = Iter>
constexpr subrange prev(ptrdiff_t amount = 1) const;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `amount` | 输入 | 有符号位置偏移，单位为迭代步数；省略时为1。正数沿反方向移动起点，负数沿正方向。 |

## 返回值说明

返回起点向反方向移动amount后的subrange副本，不改变原对象。

## 约束说明

- 向正方向移动在原end处停止；负向移动须有bidirectional_iterator，且不得越过可达的底层起始边界。
- amount及向`iter_difference_t<Iter>`的转换须可表示；prev还要求取负运算有效。
- 结果仍借用原存储，不延长元素生命周期。

## 调用示例

### SIMT 编程：按有效长度读取子区间

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 按视图遍历顺序，从 1 开始给样本加权求和。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 -10。

```cpp
#include <asc/std/ranges>

namespace row_subrange_prev {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    const int skip = length == 0 ? 0 : 1;
    asc::std::ranges::subrange<int*> tail(data + skip, data + length);
    auto view = tail.prev(skip);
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

__global__ void process_subrange_prev(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_subrange_prev::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [`asc::std::ranges::subrange`](ranges_subrange.md)
- [本头文件的接口列表](asc_std_ranges.md)
