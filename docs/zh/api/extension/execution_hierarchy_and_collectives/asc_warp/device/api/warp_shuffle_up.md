# `asc::warp_shuffle_up`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

从当前分段中编号更小的源 lane 读取值。

头文件 `<asc/warp>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <int Width = warp_size>
warp_shuffle_result<float> warp_shuffle_up(
    float value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<int> warp_shuffle_up(
    int value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<unsigned int> warp_shuffle_up(
    unsigned int value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<long long> warp_shuffle_up(
    long long value, int lane, lane_mask selected) noexcept;

template <int Width = warp_size>
warp_shuffle_result<unsigned long long> warp_shuffle_up(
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

对每个 Warp 内的一段信号求相邻差分。段首没有前驱，写入 0。每块 32 个线程，一个块处理最多 32 个元素。

```cpp
#include <asc/warp>

__global__ void TileDifference(const float* samples, float* differences, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const float value = samples[i];
    const auto previous = asc::warp_shuffle_up(value, 1, asc::active_mask());
    differences[i] = previous.valid ? value - previous.data : 0.0f;
}
```

[完整场景](../shuffle.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__warp/shuffle.h)
- [四种 Warp 换位](../shuffle.md)
