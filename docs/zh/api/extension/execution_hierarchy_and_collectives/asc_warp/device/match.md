# Warp 匹配和归约

## 产品支持情况

- Ascend 950PR、950DT 系列。

## 功能说明

头文件为 `<asc/warp>`。`warp_match_any` 找出与当前线程取值相同的参与者，`warp_match_all` 判断所选线程的值是否全部相同。其余三个接口分别求和、取最小值或取最大值。

## 函数原型

```cpp
namespace asc {
lane_mask warp_match_any(bool value, lane_mask selected) noexcept;
bool warp_match_all(bool value, lane_mask selected) noexcept;
lane_mask warp_match_any(float value, lane_mask selected) noexcept;
bool warp_match_all(float value, lane_mask selected) noexcept;
lane_mask warp_match_any(int value, lane_mask selected) noexcept;
bool warp_match_all(int value, lane_mask selected) noexcept;
lane_mask warp_match_any(unsigned int value, lane_mask selected) noexcept;
bool warp_match_all(unsigned int value, lane_mask selected) noexcept;
lane_mask warp_match_any(long long value, lane_mask selected) noexcept;
bool warp_match_all(long long value, lane_mask selected) noexcept;
lane_mask warp_match_any(unsigned long long value, lane_mask selected) noexcept;
bool warp_match_all(unsigned long long value, lane_mask selected) noexcept;
float warp_reduce_add(float value) noexcept;
int warp_reduce_add(int value) noexcept;
unsigned int warp_reduce_add(unsigned int value) noexcept;
float warp_reduce_min(float value) noexcept;
int warp_reduce_min(int value) noexcept;
unsigned int warp_reduce_min(unsigned int value) noexcept;
float warp_reduce_max(float value) noexcept;
int warp_reduce_max(int value) noexcept;
unsigned int warp_reduce_max(unsigned int value) noexcept;
}  // namespace asc
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| value | 当前线程提供的值。所有参与线程须使用同一种值类型。 |
| selected | 参与匹配的线程掩码。 |

## 返回值说明

- `warp_match_any(value, selected)` 返回选中且活动的线程中与本线程取值相同的成员掩码。本线程未被选中时返回空掩码。
- `warp_match_all(value, selected)` 在本线程被选中、掩码非空、所有选中的线程都活动且取值相同时返回 `true`。空掩码返回 `false`。
- `warp_reduce_add(value)` 把所有活动线程的输入相加，`warp_reduce_min(value)`、`warp_reduce_max(value)` 分别取最小值、最大值。每个参与线程都得到同一个结果，返回类型与 `value` 相同。

## 约束说明

匹配时，`float` 按位比较，+0.0 和 −0.0 不匹配。浮点最小值和最大值跳过 NaN，输入全为 NaN 时返回 NaN。比较正零和负零时，最小值取负零，最大值取正零。

所有调用线程使用相同的 `selected`。底层 `asc_shfl` 没有参与掩码，匹配函数只比较当前活动且选中的线程；若 `selected` 包含未到场线程，`warp_match_all` 返回假。三个归约函数只汇总当前活动线程，每个活动线程都得到结果。CUDA 的整数 `__reduce_*_sync` 接收参与掩码，CUB 的 `WarpReduce` 只保证首线程的结果有效。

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

**预期结果**　输入 {7, 2, 7, 7} 得到 {3, 1, 3, 3}。

## 关联API

- [本头文件的接口列表](../device_apis.md)

## 逐项 API 参考

- [`warp_match_all`](api/warp_match_all.md)
- [`warp_match_any`](api/warp_match_any.md)
- [`warp_reduce_add`](../warp_reduce_add.md)
- [`warp_reduce_max`](../warp_reduce_max.md)
- [`warp_reduce_min`](../warp_reduce_min.md)
