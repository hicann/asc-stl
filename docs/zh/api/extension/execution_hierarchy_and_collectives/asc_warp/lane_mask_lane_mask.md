# asc::lane_mask::lane_mask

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

用一个 32 位无符号整数构造线程掩码。默认构造得到空掩码。

## 函数原型

所属类型：[`asc::lane_mask`](lane_mask.md)。

```cpp
constexpr explicit lane_mask(unsigned int value = 0) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 32位线程掩码原始值（unsigned int，默认0即空掩码）：bit i（0起）置1表示线程 i属于该集合。 |

## 返回值说明

无返回值。

## 约束说明

掩码可以包含当前未执行到调用点的线程。要查询此刻实际参与的线程，使用 [active_mask()](active_mask.md)。

## 调用示例

对输入的每组 32 个标记从已有位图中选出低 4 位，每个线程处理一个位图字。

```cpp
#include <asc/warp>

__global__ void KeepLowLanes(const unsigned* flags, unsigned* result, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    asc::lane_mask bits{flags[i]};
    result[i] = (bits & asc::lane_mask{15u}).value();
}
```

**预期结果**　flags[i] = 3 时，result[i] 为 3。

## 关联API

- [`asc::lane_mask`](lane_mask.md)：Warp内线程的位集合；第i位对应编号为i的线程。
