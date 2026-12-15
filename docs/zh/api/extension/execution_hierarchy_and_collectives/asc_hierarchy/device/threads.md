# SIMT 线程、块、Warp 和子组编号

## 产品支持情况

- Ascend 950PR、950DT 系列。

## 功能说明

头文件为 `<asc/hierarchy>`。读取三维坐标、网格尺寸和线性编号。x 轴最先变化；子组编号描述协作组在父组中的位置。

## 函数原型

```cpp
namespace asc {
index3d thread_index_3d() noexcept;
index3d block_index_3d() noexcept;
extent3d block_extents() noexcept;
extent3d grid_extents() noexcept;
unsigned long long thread_index() noexcept;
unsigned long long block_index() noexcept;
unsigned long long thread_count() noexcept;
unsigned long long block_count() noexcept;
asc::std::uint64_t grid_thread_count() noexcept;
asc::std::uint64_t grid_thread_rank() noexcept;
unsigned int lane_id() noexcept;
unsigned int warp_index() noexcept;
unsigned int warp_count() noexcept;
template <class Group>
unsigned subgroup_count(const Group& group) noexcept;
template <class Group>
unsigned subgroup_index(const Group& group) noexcept;
}  // namespace asc
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| group | 由 cooperative_groups 创建的协作组。例如将一块 32 个线程划分为两个 16 线程的小组时，两组的编号分别为 0 和 1。 |

## 返回值说明

| 查询 | 返回值如何用于寻址 |
| --- | --- |
| `thread_index_3d()`、`block_index_3d()` | 分别为块内线程坐标和网格内块坐标，类型为 `index3d`。 |
| `block_extents()`、`grid_extents()` | 返回 `extent3d`，各轴单位分别是线程或块。 |
| `thread_index()`、`block_index()` | 把相应坐标按 `(z * size_y + y) * size_x + x` 展平。 |
| `grid_thread_rank()`、`grid_thread_count()` | 跨步循环的起点为 `block_index() * thread_count() + thread_index()`，步长为 `block_count() * thread_count()`。 |
| `lane_id()`、`warp_index()`、`warp_count()` | 块内线性线程号除以 32，余数是 lane 号，商是 Warp 号。块内 Warp 总数向上取整。 |
| `subgroup_index(group)`、`subgroup_count(group)` | 返回子组在父组内的编号与子组数。子组内部的线程编号由 `group.thread_rank()` 提供。 |

## 约束说明

Warp 按块内线程编号连续分组，每 32 个线程为一组。示例启动 2 个线程块，每块 8 列、4 行。

## 调用示例

启动两个线程块，每块 8 × 4 个线程。各线程从自己的全局编号开始，按网格线程总数跨步处理输入，最后一轮仅访问有效元素。

```cpp
#include <asc/hierarchy>

__global__ void scale(const float* input, float* output, unsigned count, float factor)
{
    const auto stride = asc::grid_thread_count();
    for (auto i = asc::grid_thread_rank(); i < count; i += stride) {
        output[i] = input[i] * factor;
    }
}
```

**预期结果**　输入为 0 到 69，count 为 70、factor 为 2 时，输出依次为 0、2、…、138。编号 0 到 5 的线程各处理两个元素。

## 用协作子组分配通道偏置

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

## 关联API

- [本头文件的接口列表](../device_apis.md)

## 逐项 API 参考

- [`block_count`](../block_count.md)
- [`block_extents`](api/block_extents.md)
- [`block_index`](../block_index.md)
- [`block_index_3d`](api/block_index_3d.md)
- [`grid_extents`](api/grid_extents.md)
- [`grid_thread_count`](api/grid_thread_count.md)
- [`grid_thread_rank`](api/grid_thread_rank.md)
- [`lane_id`](../lane_id.md)
- [`subgroup_count`](api/subgroup_count.md)
- [`subgroup_index`](api/subgroup_index.md)
- [`thread_count`](../thread_count.md)
- [`thread_index`](../thread_index.md)
- [`thread_index_3d`](api/thread_index_3d.md)
- [`warp_count`](../warp_count.md)
- [`warp_index`](../warp_index.md)
