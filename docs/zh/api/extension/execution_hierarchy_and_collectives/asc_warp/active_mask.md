# asc::active_mask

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

返回当前调用点的活动线程掩码。

## 函数原型

```cpp
namespace asc {
asc::lane_mask active_mask() noexcept;
} // namespace asc
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `asc::lane_mask` | 返回当前 Warp中处于活动状态的线程掩码。 |

## 约束说明

在 SIMT 核函数中，参与的线程须执行到同一调用点。

## 调用示例

把每个 Warp 的有效元素位置写为位图。 一维启动，每块 32 个线程，块数按输入长度向上取整。

```cpp
#include <asc/warp>

__global__ void StoreTileMask(unsigned* active_bits, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const auto active = asc::active_mask();
    if (threadIdx.x == 0) {
        active_bits[blockIdx.x] = active.value();
    }
}
```

**预期结果**　n 为 35 时，两个块分别写出 0xffffffff 和 0x7。

## 关联API

- [`asc::lane_mask`](lane_mask.md)：Warp内线程的位集合；第i位对应编号为i的线程。
