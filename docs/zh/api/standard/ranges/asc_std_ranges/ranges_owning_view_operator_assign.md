# asc::std::ranges::owning_view::`operator=`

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

`asc::std::ranges::owning_view::operator=`按所选赋值重载更新对象，并返回规定的结果。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 函数原型

所属类型：[`asc::std::ranges::owning_view`](ranges_owning_view.md)。

```cpp
// asc::std::ranges::owning_view 类内的声明节选；模板形参和其他成员由所属类提供。
owning_view<Rp>& operator=(owning_view<Rp>&& other);
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入/输出 | 赋值来源对象；左值形式复制其状态，右值形式按对应成员的移动操作转移状态。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `owning_view<Rp> &` | 返回更新后的当前对象引用，可继续进行赋值或复合操作。 |

## 约束说明

- 视图的元素访问与迭代不额外分配存储；底层范围的生命周期须覆盖所有借用视图的使用。
- owning_view仅拥有调用方传入的范围对象，不产生额外分配。

## 调用示例

### SIMT 编程：持有固定宽度的采样窗口

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 固定宽度的偏置/拥有视图读取已初始化的物理槽。 按视图遍历顺序，从 1 开始给样本加权求和。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 2。

```cpp
#include <asc/std/ranges>
#include <asc/std/array>
#include <asc/std/utility>

namespace row_owning_view_operator_assign {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Block = asc::std::array<int, 4>;
    asc::std::ranges::owning_view<Block> view(Block{data[0], data[1], data[2], data[3]});
    asc::std::ranges::owning_view<Block> pending(Block{});
    pending = asc::std::move(view);
    int result = 0;
    int weight = 1;
    auto it = pending.begin();
    const auto stop = pending.end();
    for (; it != stop; ++it) {
        result += weight++ * *it;
    }
    return result;
}
}

__global__ void process_owning_view_operator_assign(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_owning_view_operator_assign::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [`asc::std::ranges::owning_view`](ranges_owning_view.md)
- [本头文件的接口列表](asc_std_ranges.md)
