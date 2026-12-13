# `asc::partition_active`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

返回参与者中与当前线程谓词值相同的活跃 lane 掩码。

头文件 `<asc/warp>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
lane_mask partition_active(bool predicate, lane_mask participants) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `predicate` | 决定某个元素或线程是否被选中的条件。寄存器谓词接收整个向量和有效掩码。 |
| `participants` | 选择参与位置的掩码或逐元素条件。 |

## 返回值说明

返回参与者中与当前线程谓词值相同的活跃 lane 掩码。

## 约束说明

`partition_active` 返回 `lane_mask`。例如只有偶数 lane 传入 `true` 时，偶数 lane 得到偶数成员的掩码，奇数 lane 得到奇数成员的掩码。`active_group` 和两种 `partition_group` 都返回 `coalesced_group`，可用 `size()` 查成员数，用 `thread_rank()` 查自己在组内的编号。`warp_sync` 无返回值。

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

[完整场景](../groups.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__warp/groups.h)
- [按条件划分子组与同步](../groups.md)
