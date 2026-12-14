# asc::std::ranges::size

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

`asc::std::ranges::size`取得范围的元素数量。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 声明

该公开名称为常量可调用对象，不是自由函数；其实现类不属于公开契约。以下仅查询对象类型，object_type是示例名称。调用形式见参数说明及示例。

```cpp
using object_type = decltype(asc::std::ranges::size);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `range` | 输入 | 待访问或变换的输入范围；借用结果受其生命周期约束。 |

## 返回值说明

- 已知界限的数组返回`size_t`类型的数组长度。
- 成员`size()`或ADL `size`路径返回该调用结果去除引用和顶层cv后的整数类型，可能是有符号类型。
- 起止迭代器差值回退路径返回其无符号数量类型。不能统一假定所有返回值均为无符号数。

## 约束说明

- 依次尝试已知界限数组、可用的成员size、ADL size、最后是满足forward_iterator与sized_sentinel_for的差值。
- disable_sized_range会屏蔽成员与ADL分支，不能简单理解为屏蔽所有大小查询。
- 底层对象须在调用期间有效；结果是数量值，不延长元素寿命。

## 调用示例

### SIMT 编程：提取有效行的边界或统计量

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 取最后一个有效样本，空行写 0。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 -4。

```cpp
#include <asc/std/ranges>

namespace row_size {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row view(data, data + length);
    const auto count = asc::std::ranges::size(view);
    return count == 0 ? 0 : data[count - 1];
}
}

__global__ void process_size(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_size::reduce(data, requested < 4 ? requested : 4);
}
```

### SIMD 编程：按候选行索引搬运向量块

每个向量核有两个非负且有效的候选行号，均可用 int 表示。选择第二个候选，将源张量对应行的 8 个连续 float 搬到当前输出行。

```cpp
#include <asc/std/ranges>
#include "c_api/asc_simd.h"

__global__ __vector__ void gather_size_tiles(__gm__ float* input, __gm__ unsigned* indices, __gm__ float* output)
{
    asc_init();
    constexpr asc::std::size_t width = 8;
    const asc::std::size_t row = block_idx;
    int order[] = {static_cast<int>(indices[2 * row]), static_cast<int>(indices[2 * row + 1])};
    using Row = asc::std::ranges::subrange<int*>;
    Row choices(order, order + 2);
    const int selected = order[asc::std::ranges::size(choices) - 1];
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
