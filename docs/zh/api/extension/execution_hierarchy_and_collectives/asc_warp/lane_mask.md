# asc::lane_mask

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

`asc::lane_mask` 用一个 32 位无符号整数记录 Warp 中选中的线程。线程编号为 0 到 31，第 i 位为 1 就选中编号为 i 的线程。例如，`0b0101` 选中线程 0 和 2。当前线程的编号见 [asc::lane_id](../asc_hierarchy/lane_id.md)。

## 声明

```cpp
namespace asc {
class lane_mask;
} // namespace asc
```

## 约束说明

- `<<`、`>>`、`<<=`、`>>=` 的移位量须在 `[0, 31]` 内。开启断言时，在移位前检查范围。
掩码可以包含当前未执行到调用点的线程。要查询此刻实际参与的线程，使用 [active_mask()](active_mask.md)。

## 调用示例

```cpp
#include <asc/warp>

__global__ void example(unsigned int* output)
{
    const unsigned int lane = asc::lane_id();
    const asc::lane_mask mask = asc::lane_mask::this_lane();
    output[lane] = mask.value() == (1U << lane);
}
```

**预期结果**　用 1 个块、32 个线程启动，输出的 32 个 unsigned 均为 1。

## 关联API

- [掩码、活动线程与表决](device/mask.md)
- [本头文件的接口列表](asc_warp.md)
