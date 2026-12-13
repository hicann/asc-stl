# `asc::warp_sync`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

同步参与掩码选中的活跃线程。父组协同执行划分，选中的子组执行同步。

头文件 `<asc/warp>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
void warp_sync(lane_mask participants);
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `participants` | 选择参与位置的掩码或逐元素条件。 |

## 返回值说明

通过可写参数或内存产生效果，返回类型为 void。

## 约束说明

`partition_active` 返回 `lane_mask`。例如只有偶数 lane 传入 `true` 时，偶数 lane 得到偶数成员的掩码，奇数 lane 得到奇数成员的掩码。`active_group` 和两种 `partition_group` 都返回 `coalesced_group`，可用 `size()` 查成员数，用 `thread_rank()` 查自己在组内的编号。`warp_sync` 无返回值。

所有父组成员都应到达同一分组调用点。固定宽度 tile 的大小可取 1、2、4、8、16、32。`partition_active` 只在活动线程中按 `participants` 筛选，掩码中未到场的线程在真组和假组中都被排除。`warp_sync` 由活动线程一起调用，其中被选中的成员参与等待。

`partition_active` 在投票后过滤位图。`warp_sync` 用 [coalesced_threads 和 binary_partition](https://asc.gitcode.com/guide/programming_guide/advanced_programming/simt_cooperative_groups.html) 划出当前活动线程中的选中子组，只有该子组执行 `sync()`。CUDA 的 `__syncwarp(mask)` 可等待掩码指定的其他线程；950 无法在此召集另一分支的线程，完整支持需等待后续硬件。

## 调用示例

```cpp
#include <asc/warp>

__global__ void exchange_tile(float* output)
{
    extern __ubuf__ float tile[];
    const unsigned lane = threadIdx.x;
    tile[lane] = output[blockIdx.x * 32 + lane];
    asc::warp_sync(asc::active_mask());
    output[blockIdx.x * 32 + lane] = tile[lane ^ 1];
}
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__warp/groups.h)
- [按条件划分子组与同步](../groups.md)
