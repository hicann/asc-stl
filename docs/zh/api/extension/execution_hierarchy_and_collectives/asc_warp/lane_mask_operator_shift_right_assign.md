# asc::lane_mask::`operator>>=`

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

`asc::lane_mask::operator>>=`把当前线程掩码右移指定位置。

## 函数原型

所属类型：[`asc::lane_mask`](lane_mask.md)。

```cpp
constexpr asc::lane_mask& operator>>=(int shift) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `shift` | 输入 | 右移位数（0 到 31）：本对象的掩码按位右移（高位补0）后写回自身。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `asc::lane_mask&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |

## 约束说明

移位数 `shift` 须在 0 到 31 之间。

## 调用示例

对输入的每组 32 个标记向前一位传递标记，每个线程处理一个位图字。

```cpp
#include <asc/warp>

__global__ void ShiftToPredecessors(const unsigned* flags, unsigned* result, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    asc::lane_mask bits{flags[i]};
    bits >>= 1;
    result[i] = bits.value();
}
```

**预期结果**　flags[i] = 3 时，result[i] 为 1。

## 关联API

- [`asc::lane_mask`](lane_mask.md)：Warp内线程的位集合；第i位对应编号为i的线程。
