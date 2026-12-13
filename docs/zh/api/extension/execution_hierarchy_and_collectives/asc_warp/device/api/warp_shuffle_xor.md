# `asc::warp_shuffle_xor`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

将 lane 编号与指定值异或后，从对应的源 lane 读取。

头文件 `<asc/warp>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <int Width = warp_size>
warp_shuffle_result<float> warp_shuffle_xor(
    float value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<int> warp_shuffle_xor(
    int value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<unsigned int> warp_shuffle_xor(
    unsigned int value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<long long> warp_shuffle_xor(
    long long value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<unsigned long long> warp_shuffle_xor(
    unsigned long long value, int lane, lane_mask selected) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `value` | 该位置的值，或用于广播、转换的标量。 |
| `lane` | 当前分段中的源编号、相对距离或 XOR 掩码，取决于所选 shuffle。 |
| `selected` | 选择参与位置的掩码或逐元素条件。 |

## 返回值说明

返回 {data, valid}。源、目标 lane 均活跃且被选中、源位置在当前分段内时 valid 为 true。否则 data 保留调用者的输入值。

## 约束说明

同一 Warp 中参与本次操作的线程必须在同一调用点执行。

## 调用示例

每块 32 个线程，每四个相邻线程处理四个通道。idx 将本组第 0 个通道的 64 位记录号广播给组员，down 读取后一通道，xor 与相邻的奇偶通道交换。仅在对应源线程有效时写入差值，末尾不足四个通道也可调用。输入值 [2,5,4,9] 的后向差为 [3,-1,5,0]，配对值为 [5,2,9,4]。

```cpp
#include <asc/warp>

__global__ void channel_neighbors(const float* x, const unsigned long long* ids,
    float* difference, float* paired, unsigned long long* reference, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) return;
    const auto active = asc::active_mask();
    const auto leader = asc::warp_shuffle_idx<4>(ids[i], 0, active);
    const auto next = asc::warp_shuffle_down<4>(x[i], 1, active);
    const auto partner = asc::warp_shuffle_xor<4>(x[i], 1, active);
    reference[i] = leader.data;
    difference[i] = next.valid ? next.data - x[i] : 0.0f;
    paired[i] = partner.data;
}
```

[完整场景](../shuffle.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__warp/shuffle.h)
- [四种 Warp 换位](../shuffle.md)
