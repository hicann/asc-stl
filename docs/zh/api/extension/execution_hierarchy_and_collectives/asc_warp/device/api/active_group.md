# `asc::active_group`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

获取当前汇合执行的线程组，可用于组内选举和划分。

头文件 `<asc/warp>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
[[nodiscard]] ::cooperative_groups::coalesced_group active_group() noexcept;
```

## 参数说明

无。

## 返回值说明

获取当前汇合执行的线程组，可用于组内选举和划分。

## 约束说明

`partition_active` 返回 `lane_mask`。例如只有偶数 lane 传入 `true` 时，偶数 lane 得到偶数成员的掩码，奇数 lane 得到奇数成员的掩码。`active_group` 和两种 `partition_group` 都返回 `coalesced_group`，可用 `size()` 查成员数，用 `thread_rank()` 查自己在组内的编号。`warp_sync` 无返回值。

## 调用示例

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

[完整场景](../groups.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__warp/groups.h)
- [按条件划分子组与同步](../groups.md)
