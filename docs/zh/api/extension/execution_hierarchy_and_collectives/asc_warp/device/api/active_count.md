# `asc::active_count`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

返回 group 中已置位的 lane 数。

头文件 `<asc/warp>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
unsigned active_count(lane_mask group) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `group` | 作为查询或划分对象的线程组或成员掩码。 |

## 返回值说明

返回 group 中已置位的 lane 数。

## 约束说明

只检查传入掩码的位。若只统计当前活跃线程，将 group 与 active_mask() 先求交。

## 调用示例

### 调用场景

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

### 调用场景

为每个分类标签写出它在当前 Warp 内出现的次数。每块 32 个线程，一个块处理最多 32 个元素。

```cpp
#include <asc/warp>

__global__ void LabelFrequency(const unsigned* labels, unsigned* counts, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const auto peers = asc::warp_match_any(labels[i], asc::active_mask());
    counts[i] = asc::active_count(peers);
}
```

[完整场景](../match.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__warp/lane_mask.h)
- [掩码、活动线程与表决](../mask.md)
