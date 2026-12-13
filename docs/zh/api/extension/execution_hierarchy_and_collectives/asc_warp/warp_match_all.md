# asc::warp_match_all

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

判断选中的活动线程是否都与当前线程取值相同。

## 函数原型

### 原型1

```cpp
namespace asc {
bool warp_match_all(bool value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### 原型2

```cpp
namespace asc {
bool warp_match_all(float value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### 原型3

```cpp
namespace asc {
bool warp_match_all(int value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### 原型4

```cpp
namespace asc {
bool warp_match_all(long long value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### 原型5

```cpp
namespace asc {
bool warp_match_all(unsigned int value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### 原型6

```cpp
namespace asc {
bool warp_match_all(unsigned long long value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

## 参数说明

`value` 是当前线程提供的值。`participants` 的第 i 位为 1 表示选择编号为 i 的线程，默认选择全部 32 个位置。

## 返回值说明

返回 `bool`。选中的活动线程都与当前线程取值相同时为 `true`。

## 约束说明

在 SIMT 核函数中，参与的线程须执行到同一调用点。浮点数按二进制表示比较，例如 `+0.0f` 和 `-0.0f` 的位模式不同。

## 调用示例

检查每组标签是否可以用单一标签编码。 一维启动，每块 32 个线程，块数按输入长度向上取整。

```cpp
#include <asc/warp>

__global__ void MarkUniformLabels(const unsigned* labels, unsigned* uniform, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const bool same = asc::warp_match_all(labels[i], asc::active_mask());
    if (threadIdx.x == 0) {
        uniform[blockIdx.x] = same;
    }
}
```

**预期结果**　输入 {4, 4, 4} 时，uniform[0] 为 1。

## 关联API

- [`asc::lane_mask`](lane_mask.md)：Warp内Lane的位集合；第i位对应编号为i的Lane。
