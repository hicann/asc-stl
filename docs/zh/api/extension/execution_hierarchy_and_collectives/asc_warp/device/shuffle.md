# 四种 Warp 换位

## 产品支持情况

- Ascend 950PR、950DT 系列。

## 功能说明

头文件为 `<asc/warp>`。`warp_shuffle_idx` 按组内编号取值。设当前线程在组内的编号为 i，`warp_shuffle_up` 从 i − 偏移量取值，`warp_shuffle_down` 从 i + 偏移量取值，`warp_shuffle_xor` 从 i 与掩码按位异或所得的编号取值。

## 函数原型

```cpp
namespace asc {
template<class T> struct warp_shuffle_result { T data; bool valid = false; };

template <int Width = warp_size>
warp_shuffle_result<float> warp_shuffle_idx(
    float value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<int> warp_shuffle_idx(
    int value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<unsigned int> warp_shuffle_idx(
    unsigned int value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<long long> warp_shuffle_idx(
    long long value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<unsigned long long> warp_shuffle_idx(
    unsigned long long value, int lane, lane_mask selected) noexcept;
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
template <int Width = warp_size>
warp_shuffle_result<float> warp_shuffle_down(
    float value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<int> warp_shuffle_down(
    int value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<unsigned int> warp_shuffle_down(
    unsigned int value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<long long> warp_shuffle_down(
    long long value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<unsigned long long> warp_shuffle_down(
    unsigned long long value, int lane, lane_mask selected) noexcept;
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
}  // namespace asc
```

## 参数说明

- `Width` 将 Warp 按线程编号划为连续的等宽小组，默认 32。`T` 是 `warp_shuffle_result<T>` 中 `data` 的类型，与输入 `value` 的类型相同。
- `value` 是每个线程愿意给其他线程读取的值。`selected` 的第 i 位为 1，表示 lane i 可以参与换位。
- 第二个参数 `lane` 在四个函数中的意义不同。设当前线程在小组内的编号为 i，它们读取的源编号如下。

| 函数 | 第二个参数的含义 | 源线程的组内编号 |
| --- | --- | --- |
| `warp_shuffle_idx` | 指定编号 | `lane` |
| `warp_shuffle_up` | 向较小编号偏移的距离 | `i - lane` |
| `warp_shuffle_down` | 向较大编号偏移的距离 | `i + lane` |
| `warp_shuffle_xor` | 与当前编号按位异或的整数 | `i ^ lane` |

## 返回值说明

读取成功时，`data` 为源线程提供的值，`valid` 为 `true`。如果源线程未活动、源线程或调用线程未被选中，或源编号越过组边界，`data` 保留调用线程自己的输入，`valid` 为 `false`。

## 约束说明

`Width` 可取 1、2、4、8、16、32。同次调用传入相同的 `selected`。四个函数都要求第二个参数在 0 到 `Width - 1` 之间，超出此范围时返回本线程的输入和 `valid == false`。

底层 [asc_shfl](https://asc.gitcode.com/api/SIMT-API/Warp_functions/Warp_shfl_functions/asc_shfl.html) 接收源线程编号和分段宽度，没有参与掩码参数。四个换位函数在软件中检查调用线程和源线程是否同时属于 `selected & active_mask()`。CUDA/CCCL 的掩码还约定哪些线程必须到达调用点。950 对这种同步的支持尚不完整，需等待后续硬件支持。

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

**预期结果**　输入 {2, 5, 4, 9} 得到 {0, 3, -1, 5}。

## 从一组四个通道取参考值、后继和配对通道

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

## 关联API

- [本头文件的接口列表](../device_apis.md)

## 逐项 API 参考

- [`warp_shuffle_down`](api/warp_shuffle_down.md)
- [`warp_shuffle_idx`](api/warp_shuffle_idx.md)
- [`warp_shuffle_result`](../warp_shuffle_result.md)
- [`warp_shuffle_up`](api/warp_shuffle_up.md)
- [`warp_shuffle_xor`](api/warp_shuffle_xor.md)
