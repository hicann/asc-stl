# asc::lane_mask::all_less_equal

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

`asc::lane_mask::all_less_equal`返回线程编号不大于当前线程的掩码。

## 函数原型

所属类型：[`asc::lane_mask`](lane_mask.md)。

```cpp
static asc::lane_mask all_less_equal() noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `asc::lane_mask` | 返回线程编号不大于当前线程的掩码。 |

## 约束说明

只计入当前调用点的活动线程。

## 调用示例

```cpp
#include <asc/warp>

__global__ void example(unsigned int* output)
{
    const unsigned int lane = asc::lane_id();
    const asc::lane_mask mask = asc::lane_mask::all_less_equal();
    output[lane] = mask.value() == ((lane == 31U ? 0xffffffffU : (1U << (lane + 1U)) - 1U));
}
```

**预期结果**　用 1 个块、32 个线程启动，输出的 32 个 unsigned 均为 1。

## 关联API

- [`asc::lane_mask`](lane_mask.md)：Warp内线程的位集合；第i位对应编号为i的线程。
