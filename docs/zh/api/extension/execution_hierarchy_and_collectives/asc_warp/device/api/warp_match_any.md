# `asc::warp_match_any`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

返回选中线程中值与调用线程相同的成员掩码。

头文件 `<asc/warp>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
lane_mask warp_match_any(bool value, lane_mask selected) noexcept;

lane_mask warp_match_any(float value, lane_mask selected) noexcept;

lane_mask warp_match_any(int value, lane_mask selected) noexcept;

lane_mask warp_match_any(unsigned int value, lane_mask selected) noexcept;

lane_mask warp_match_any(long long value, lane_mask selected) noexcept;

lane_mask warp_match_any(unsigned long long value, lane_mask selected) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `value` | 该位置的值，或用于广播、转换的标量。 |
| `selected` | 选择参与位置的掩码或逐元素条件。 |

## 返回值说明

返回与调用线程的值匹配的已选活跃 lane 掩码。未选中调用线程时返回空掩码。

## 约束说明

- `warp_match_any(value, selected)` 返回选中且活动的线程中与本线程取值相同的成员掩码。本线程未被选中时返回空掩码。
- `warp_match_all(value, selected)` 在本线程被选中、掩码非空、所有选中的线程都活动且取值相同时返回 `true`。空掩码返回 `false`。
- `warp_reduce_add(value)` 把所有活动线程的输入相加，`warp_reduce_min(value)`、`warp_reduce_max(value)` 分别取最小值、最大值。每个参与线程都得到同一个结果，返回类型与 `value` 相同。

## 调用示例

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

- [头文件声明](../../../../../../../../experimental/include/asc/__warp/collectives.h)
- [Warp 匹配和归约](../match.md)
