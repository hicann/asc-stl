# asc::lane_mask::operator unsigned int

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

`asc::lane_mask::operator unsigned int`返回线程掩码的32位整数表示。

## 函数原型

```cpp
constexpr explicit asc::lane_mask::operator unsigned int() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `unsigned int` | 返回线程掩码的32位整数表示。 |

## 约束说明

结果的第 i 位对应 Warp 中编号为 i 的线程。

## 调用示例

对输入的每组 32 个标记将当前有效选择写成紧凑的 32 位字，每个线程处理一个位图字。

```cpp
#include <asc/warp>

__global__ void SaveSelection(const unsigned* flags, unsigned* result, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    asc::lane_mask bits{flags[i]};
    const auto first = bits & asc::lane_mask{1u};
    result[i] = static_cast<unsigned>(first);
}
```

**预期结果**　flags[i] = 3 时，result[i] 为 1。

## 关联API

- [`asc::lane_mask`](lane_mask.md)：Warp内线程的位集合；第i位对应编号为i的线程。
