# asc::warp_shuffle_idx

## 产品支持情况

<!-- npu="950" id1 -->
- Ascend 950PR&950DT系列产品：支持
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3系列产品：不支持
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2系列产品：不支持
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2推理产品：不支持
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas推理系列产品AI Core：不支持
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas推理系列产品Vector Core：不支持
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas训练系列产品：不支持
<!-- end id7 -->

## 功能说明

头文件为 `<asc/warp>`。

读取同一分组内另一个线程提供的值。`source_lane` 指定组内的源线程编号，从 0 开始。

## 函数原型

### 原型1

```cpp
namespace asc {
template <int Width = 32>
asc::warp_shuffle_result<float> warp_shuffle_idx(
    float value, int source_lane, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
}  // namespace asc
```

### 原型2

```cpp
namespace asc {
template <int Width = 32>
asc::warp_shuffle_result<int> warp_shuffle_idx(
    int value, int source_lane, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
}  // namespace asc
```

### 原型3

```cpp
namespace asc {
template <int Width = 32>
asc::warp_shuffle_result<long long> warp_shuffle_idx(
    long long value, int source_lane, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
}  // namespace asc
```

### 原型4

```cpp
namespace asc {
template <int Width = 32>
asc::warp_shuffle_result<unsigned int> warp_shuffle_idx(
    unsigned int value, int source_lane, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
}  // namespace asc
```

### 原型5

```cpp
namespace asc {
template <int Width = 32>
asc::warp_shuffle_result<unsigned long long> warp_shuffle_idx(
    unsigned long long value, int source_lane, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
}  // namespace asc
```

## 参数说明

- `Width` 为每组的线程数，可取 1、2、4、8、16 或 32，默认 32。
- `value` 为当前线程提供的值。`source_lane` 指定组内的源线程编号，从 0 开始。
- `participants` 为参与线程的掩码。第 i 位为 1 表示选择 Warp 中编号为 i 的线程。

## 返回值说明

返回 `warp_shuffle_result<T>`，其中 `T` 与输入值类型相同。`valid` 为真时，`data` 是源线程提供的值。源线程越界、跨组或调用线程和源线程中有一方未参与时，`valid` 为假。

## 约束说明

- 当源线程超出当前组时，返回结果的 `valid` 为 `false`。仅在 `valid` 为 `true` 时读取 `data`。
参与的线程须在同一调用点使用相同的掩码。仅在 `valid` 为真时使用 `data` 作为源线程的值。

## 调用示例

对每段采样减去该段的首个采样。 一维启动，每块 32 个线程，块数按输入长度向上取整。

```cpp
#include <asc/warp>

__global__ void NormalizeTile(const float* input, float* output, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const float value = input[i];
    const auto source = asc::warp_shuffle_idx(value, 0, asc::active_mask());
    output[i] = source.valid ? value - source.data : 0.0f;
}
```

**预期结果**　输入 {2, 5, 4} 时，输出 {0, 3, 2}。

## 关联API

- [`asc::lane_mask`](lane_mask.md)：Warp内Lane的位集合；第i位对应编号为i的Lane。
