# `asc::subgroup_index`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

返回当前子组在父组中的编号，即 group.meta_group_rank()。

头文件 `<asc/hierarchy>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class Group>
unsigned subgroup_index(const Group& group) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `group` | 作为查询或划分对象的线程组或成员掩码。 |

## 返回值说明

返回当前子组在父组中的编号，即 group.meta_group_rank()。

## 约束说明

group 须提供 meta_group_size() 或 meta_group_rank()。在组内查询，子组编号从零开始。

## 调用示例

以每块 32 个线程启动一维网格，每块处理交错前已分成两段的 32 个样本。前、后 16 个样本分别使用 bias[0]、bias[1]。所有线程先参与分组，然后对最后一块做边界判断。group.meta_group_rank() 给出组号，tile.thread_rank() 给出组内编号。例如 count 为 35 时，第二块只有前三个样本参与写回。

```cpp
#include <asc/hierarchy>
#include <simt_api/cooperative_groups.h>

__global__ void add_channel_bias(const float* input, const float* bias, float* output, unsigned count)
{
    auto tile = cooperative_groups::tiled_partition<16>(cooperative_groups::this_thread_block());
    const auto channel = asc::subgroup_index(tile);
    const auto base = asc::block_index() * asc::subgroup_count(tile) * 16;
    const auto i = base + channel * 16 + tile.thread_rank();
    if (i < count) output[i] = input[i] + bias[channel];
}
```

[完整场景](../threads.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__hierarchy/queries.h)
- [SIMT 线程、块、Warp 和子组编号](../threads.md)
