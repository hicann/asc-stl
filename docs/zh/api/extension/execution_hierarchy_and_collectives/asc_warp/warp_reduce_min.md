# asc::warp_reduce_min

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

取当前 Warp 中活动线程提供的最小值。

## 函数原型

### 原型1

```cpp
namespace asc {
float warp_reduce_min(float value) noexcept;
} // namespace asc
```

### 原型2

```cpp
namespace asc {
int warp_reduce_min(int value) noexcept;
} // namespace asc
```

### 原型3

```cpp
namespace asc {
unsigned int warp_reduce_min(unsigned int value) noexcept;
} // namespace asc
```

## 参数说明

`value` 是当前线程参与运算的值，支持 `int`、`unsigned int` 和 `float`。

## 返回值说明

每个参与线程得到相同的最小值，返回类型与 `value` 相同。

## 约束说明

昇腾 950 的这个重载规约调用点全部活跃 lane，结果返回给每个活跃线程。显式参与掩码参数尚待硬件支持。

在 SIMT 核函数中，参与的线程须执行到同一调用点。

## 调用示例

将每个 Warp 的最小值写入部分归约缓冲区。 一维启动，每块 32 个线程，块数按输入长度向上取整。

```cpp
#include <asc/warp>

__global__ void TileMinimum(const float* input, float* partial, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const float value = asc::warp_reduce_min(input[i]);
    if (threadIdx.x == 0) {
        partial[blockIdx.x] = value;
    }
}
```

**预期结果**　输入 {2, -1, 7} 时，partial[0] 为 -1。

## 关联API

- [本头文件的接口列表](asc_warp.md)
