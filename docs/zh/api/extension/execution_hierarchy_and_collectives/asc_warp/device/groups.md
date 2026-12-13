# 按条件划分子组与同步

## 产品支持情况

- Ascend 950PR、950DT 系列。

## 功能说明

`partition_active` 根据每个线程传入的真假值，把参与线程分为两组，返回与当前线程结果相同的那一组的掩码。`active_group()` 取得正在一起执行的线程组。`partition_group` 将给定的父组按真假值一分为二，返回调用线程所在的子组。`warp_sync` 让选中的活动线程等待彼此到达，再继续执行。

## 函数原型

```cpp
namespace asc {
lane_mask partition_active(bool predicate, lane_mask participants) noexcept;
[[nodiscard]] ::cooperative_groups::coalesced_group active_group() noexcept;
[[nodiscard]] ::cooperative_groups::coalesced_group partition_group(
    const ::cooperative_groups::coalesced_group& parent, bool predicate) noexcept;
template <unsigned Size, class Parent>
[[nodiscard]] ::cooperative_groups::coalesced_group partition_group(
    const ::cooperative_groups::thread_block_tile<Size, Parent>& parent, bool predicate) noexcept;
void warp_sync(lane_mask participants);
}  // namespace asc
```

## 参数说明

- `predicate` 是本线程的判断结果。`participants` 的每个置位选中一个线程，用 `active_mask()` 可选中当前所有活动线程。
- 第一个 `partition_group` 重载接收活动线程组 `parent`。第二个接收固定宽度的 `thread_block_tile<Size, Parent>`，`Size` 是 tile 的线程数，`Parent` 是创建这个 tile 的父组类型，两者可从参数推导。

## 返回值说明

`partition_active` 返回 `lane_mask`。例如只有偶数 lane 传入 `true` 时，偶数 lane 得到偶数成员的掩码，奇数 lane 得到奇数成员的掩码。`active_group` 和两种 `partition_group` 都返回 `coalesced_group`，可用 `size()` 查成员数，用 `thread_rank()` 查自己在组内的编号。`warp_sync` 无返回值。

## 约束说明

所有父组成员都应到达同一分组调用点。固定宽度 tile 的大小可取 1、2、4、8、16、32。`partition_active` 只在活动线程中按 `participants` 筛选，掩码中未到场的线程在真组和假组中都被排除。`warp_sync` 由活动线程一起调用，其中被选中的成员参与等待。

`partition_active` 在投票后过滤位图。`warp_sync` 用 [coalesced_threads 和 binary_partition](https://asc.gitcode.com/guide/programming_guide/advanced_programming/simt_cooperative_groups.html) 划出当前活动线程中的选中子组，只有该子组执行 `sync()`。CUDA 的 `__syncwarp(mask)` 可等待掩码指定的其他线程；950 无法在此召集另一分支的线程，完整支持需等待后续硬件。

## 调用示例

将各块内的非负样本排在负样本之前，两组内部保留输入顺序。输入和输出使用独立缓冲区。每块 32 个线程，一个块处理最多 32 个元素。

```cpp
#include <asc/warp>

__global__ void PartitionSamples(const float* input, float* output, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const float value = input[i];
    const bool keep = value >= 0.0f;
    const auto positives = asc::warp_ballot(keep);
    const auto peers = asc::partition_active(keep, asc::active_mask());
    const auto position = asc::active_rank(peers) + (keep ? 0u : asc::active_count(positives));
    output[i - threadIdx.x + position] = value;
}
```

**预期结果**　输入 {-3, 2, -1, 7} 得到 {2, 7, -3, -1}。

## 按活动组或固定 tile 统计同类样本

每块 32 个线程。第一个入口处理尾块，仅进入分支的线程组成活动组。第二个入口处理完整块，先切成两个 16 线程的 tile，再在各自的 tile 内按样本正负分组。两个入口都向 sizes[i] 写出本线程所在子组的人数。若完整块全为正，两个入口分别写 32 和 16。

```cpp
#include <asc/warp>
#include <simt_api/cooperative_groups.h>

__global__ void count_active_sign(const float* samples, unsigned* sizes, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < n) {
        auto parent = asc::active_group();
        auto peers = asc::partition_group(parent, samples[i] >= 0.0f);
        sizes[i] = peers.size();
    }
}

__global__ void count_tile_sign(const float* samples, unsigned* sizes)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    auto parent = cooperative_groups::tiled_partition<16>(cooperative_groups::this_thread_block());
    auto peers = asc::partition_group(parent, samples[i] >= 0.0f);
    sizes[i] = peers.size();
}
```

## 关联API

- [本头文件的接口列表](../device_apis.md)

## 逐项 API 参考

- [`active_group`](api/active_group.md)
- [`partition_active`](api/partition_active.md)
- [`partition_group`](api/partition_group.md)
- [`warp_sync`](api/warp_sync.md)
