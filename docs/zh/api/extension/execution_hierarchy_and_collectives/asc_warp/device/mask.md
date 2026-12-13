# 掩码、活动线程与表决

## 产品支持情况

- Ascend 950PR、950DT 系列。

## 功能说明

一个 Warp 最多有 32 个线程，线程在 Warp 内的编号叫 lane。`asc::lane_mask` 用一个 32 位无符号数表示线程集合，第 i 位为 1 就表示选中了 lane i。例如 `lane_mask{5}` 选中 lane 0 和 2。

`asc::warp_all`、`asc::warp_any` 和 `asc::warp_ballot` 都在同一个 Warp 内同步投票。执行到这次调用的每个线程各投一票，每个参与线程都得到相同的结果。在 `if` 分支里调用时，只有进入该分支的线程参加。

| 各活动线程传入的值 | `warp_all` | `warp_any` |
| --- | --- | --- |
| 全为真 | `true` | `true` |
| 有真也有假 | `false` | `true` |
| 全为假 | `false` | `false` |

## 接口原型

```cpp
namespace asc {
class lane_mask {
public:
    constexpr explicit lane_mask(unsigned bits = 0) noexcept;
    constexpr unsigned value() const noexcept;
    constexpr explicit operator unsigned() const noexcept;
    static constexpr lane_mask all() noexcept;
    static constexpr lane_mask none() noexcept;
    constexpr bool operator==(lane_mask other) const noexcept;
    constexpr bool operator!=(lane_mask other) const noexcept;
    constexpr lane_mask operator~() const noexcept;
    constexpr lane_mask operator&(lane_mask other) const noexcept;
    constexpr lane_mask& operator&=(lane_mask other) noexcept;
    constexpr lane_mask operator|(lane_mask other) const noexcept;
    constexpr lane_mask& operator|=(lane_mask other) noexcept;
    constexpr lane_mask operator^(lane_mask other) const noexcept;
    constexpr lane_mask& operator^=(lane_mask other) noexcept;
    constexpr lane_mask operator<<(int amount) const noexcept;
    constexpr lane_mask& operator<<=(int amount) noexcept;
    constexpr lane_mask operator>>(int amount) const noexcept;
    constexpr lane_mask& operator>>=(int amount) noexcept;
    static lane_mask this_lane() noexcept;
    static lane_mask all_less() noexcept;
    static lane_mask all_less_equal() noexcept;
    static lane_mask all_greater() noexcept;
    static lane_mask all_greater_equal() noexcept;
    static lane_mask all_not_equal() noexcept;
};

lane_mask active_mask() noexcept;
unsigned active_count(lane_mask group) noexcept;
unsigned active_rank(lane_mask group) noexcept;

lane_mask warp_ballot(bool predicate) noexcept;
bool warp_all(bool predicate) noexcept;
bool warp_any(bool predicate) noexcept;
}  // namespace asc
```

## 参数说明

- `predicate` 是本线程的判断结果。例如传入 `lane == 0`，只有 0 号线程投真票。三个表决函数都只接收这个布尔值，无需传入线程掩码。
- `bits` 是用来构造掩码的 32 位整数，省略时取 0。`other` 是与当前掩码做比较或位运算的另一个掩码。
- `amount` 是左移或右移的位数。`group` 是传给 `active_count` 或 `active_rank` 的掩码，两者只统计其中已经置 1 的位。

## 返回值说明

**构造、读取和组合掩码**

- `value()` 和 `static_cast<unsigned>(mask)` 都返回保存的 32 位整数。`all()` 返回 32 位全为 1 的掩码，`none()` 返回 0。
- `==`、`!=` 比较两个掩码的所有位。`~` 逐位取反，`&` 取交集，`|` 取并集，`^` 只保留恰好出现在一个掩码中的位。
- `<<` 把置位移向较大编号，`>>` 移向较小编号，超出 0 到 31 的位被丢弃。`&=`、`|=`、`^=`、`<<=`、`>>=` 做对应运算，写回左侧掩码并返回它的引用。

**按当前 lane 选线程**

| 静态成员 | 结果中的线程编号 |
| --- | --- |
| `this_lane()`、`all_not_equal()` | 分别选中当前 lane，以及除当前 lane 外的所有编号。 |
| `all_less()`、`all_less_equal()` | 分别选中小于、小于等于当前 lane 的编号。 |
| `all_greater()`、`all_greater_equal()` | 分别选中大于、大于等于当前 lane 的编号。 |

**活动线程与表决**

- `active_mask()` 返回当前执行到调用点的活动线程掩码。前述按编号构造的掩码可以包含未活动的线程。
- `active_count(group)` 返回 `group` 中置 1 的位数。`active_rank(group)` 返回其中编号小于当前 lane 的位数，即使当前 lane 未被选中也能计算。例如 `group = lane_mask{5}` 时，lane 3 得到 2。
- `warp_ballot(predicate)` 返回投真票的活动线程掩码。`warp_all(predicate)` 判断是否全票为真，`warp_any(predicate)` 判断是否至少有一票为真。

## 约束说明

投票只汇总线程传入的布尔值。如果一个线程要读取另一个线程刚写入的内存，仍需使用相应的内存同步操作。

掩码的移位数小于 0 或大于等于 32 时，结果为空掩码。

950 的 `asc_all`、`asc_any` 和 `asc_ballot` 只接收判断值。CUDA 的三个 `_sync` 投票函数还接收参与掩码。显式指定并等待掩码内线程的能力尚不完整，需等待后续硬件支持。投票后对结果做按位与，只会筛选返回值。

## 调用示例

将目标标签的位置压缩为位图。最后一个 Warp 中超过输入长度的线程提前返回，只有剩余线程投票。每块 32 个线程，一个块处理最多 32 个元素。

```cpp
#include <asc/warp>

__global__ void PackLabels(const int* labels, unsigned* bits, unsigned n, int target)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const auto hits = asc::warp_ballot(labels[i] == target);
    if (threadIdx.x == 0) {
        bits[blockIdx.x] = hits.value();
    }
}
```

**预期结果**　输入 {8, 3, 8, 2}，目标标签为 8 时，bits[0] 为 0x5。

## 关联API

- [本头文件的接口列表](../device_apis.md)

## 逐项 API 参考

- [`active_count`](api/active_count.md)
- [`active_mask`](../active_mask.md)
- [`active_rank`](api/active_rank.md)
- [`lane_mask`](../lane_mask.md)
- [`warp_all`](../warp_all.md)
- [`warp_any`](../warp_any.md)
- [`warp_ballot`](../warp_ballot.md)
