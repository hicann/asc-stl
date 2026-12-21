# asc::std::ranges::views::counted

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

`asc::std::ranges::views::counted` 从迭代器和非负计数构造视图，返回类型取决于迭代器类别。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 声明

该名称是公开的常量函数对象；对象的实现类型不构成接口承诺。以下为调用形式，省略的可选参数以各原型约束为准。

```cpp
// asc::std::ranges::views 类内的声明节选；模板形参和其他成员由所属类提供。
counted(iterator, count);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `iterator` | 输入 | 生成固定长度视图的起始迭代器。 |
| `count` | 输入 | 要处理、保留或跳过的元素数量。 |

## 返回值说明

返回从起始迭代器开始、包含指定数量元素的视图。

| 调用形式 | 返回类型 |
| --- | --- |
| 连续迭代器 | `span<remove_reference_t<iter_reference_t<Iterator>>>` |
| 非连续随机访问迭代器 | `subrange<Iterator>` |
| 其他支持的迭代器 | `subrange<counted_iterator<Iterator>, default_sentinel_t>` |

## 约束说明

- 视图的元素访问与迭代不额外分配存储；底层范围的生命周期须覆盖所有借用视图的使用。
- 开启库断言时，在将计数转为无符号长度或计算尾迭代器之前检查非负条件。
- `count`不得为负，且区间内的元素须可访问。

## 调用示例

### SIMT 编程：按有效元素数构造采样区间

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 按视图遍历顺序，从 1 开始给样本加权求和。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 -10。

```cpp
#include <asc/std/ranges>

namespace row_views_counted {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    auto view = asc::std::ranges::views::counted(data, static_cast<int>(length));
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

__global__ void process_views_counted(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_views_counted::reduce(data, requested < 4 ? requested : 4);
}
```

### SIMD 编程：按候选行索引搬运向量块

每个向量核有两个非负且有效的候选行号，均可用 int 表示。选择第一个候选，将源张量对应行的 8 个连续 float 搬到当前输出行。

```cpp
#include <asc/std/ranges>
#include "c_api/asc_simd.h"

__global__ __vector__ void gather_views_counted_tiles(__gm__ float* input, __gm__ unsigned* indices, __gm__ float* output)
{
    asc_init();
    constexpr asc::std::size_t width = 8;
    const asc::std::size_t row = block_idx;
    int order[] = {static_cast<int>(indices[2 * row]), static_cast<int>(indices[2 * row + 1])};
    using Row = asc::std::ranges::subrange<int*>;
    Row choices(order, order + 2);
    auto chosen = asc::std::ranges::views::counted(order, 1);
    const int selected = *chosen.begin();
    const auto first = static_cast<asc::std::size_t>(selected) * width;
    __ubuf__ float values[width];
    asc_copy_gm2ub(values, input + first, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + row * width, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
