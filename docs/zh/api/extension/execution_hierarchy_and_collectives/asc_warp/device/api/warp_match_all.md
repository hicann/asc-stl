# `asc::warp_match_all`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

检查选中线程的值是否全部相同。

头文件 `<asc/warp>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
bool warp_match_all(bool value, lane_mask selected) noexcept;

bool warp_match_all(float value, lane_mask selected) noexcept;

bool warp_match_all(int value, lane_mask selected) noexcept;

bool warp_match_all(unsigned int value, lane_mask selected) noexcept;

bool warp_match_all(long long value, lane_mask selected) noexcept;

bool warp_match_all(unsigned long long value, lane_mask selected) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `value` | 该位置的值，或用于广播、转换的标量。 |
| `selected` | 选择参与位置的掩码或逐元素条件。 |

## 返回值说明

当前线程被选中，且每个选中 lane 都活跃并与当前值匹配时返回 true。空掩码返回 false。浮点值按位匹配。

## 约束说明

- `warp_match_any(value, selected)` 返回选中且活动的线程中与本线程取值相同的成员掩码。本线程未被选中时返回空掩码。
- `warp_match_all(value, selected)` 在本线程被选中、掩码非空、所有选中的线程都活动且取值相同时返回 `true`。空掩码返回 `false`。
- `warp_reduce_add(value)` 把所有活动线程的输入相加，`warp_reduce_min(value)`、`warp_reduce_max(value)` 分别取最小值、最大值。每个参与线程都得到同一个结果，返回类型与 `value` 相同。

所有调用线程使用相同的 `selected`。底层 `asc_shfl` 没有参与掩码，匹配函数只比较当前活动且选中的线程；若 `selected` 包含未到场线程，`warp_match_all` 返回假。三个归约函数只汇总当前活动线程，每个活动线程都得到结果。CUDA 的整数 `__reduce_*_sync` 接收参与掩码，CUB 的 `WarpReduce` 只保证首线程的结果有效。

## 调用示例

```cpp
#include <asc/warp>

__global__ void uniform_labels(const unsigned* labels, unsigned* uniform)
{
    const auto i = blockIdx.x * 32 + threadIdx.x;
    const bool same = asc::warp_match_all(labels[i], asc::active_mask());
    if (threadIdx.x == 0) uniform[blockIdx.x] = same;
}
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__warp/collectives.h)
- [Warp 匹配和归约](../match.md)
