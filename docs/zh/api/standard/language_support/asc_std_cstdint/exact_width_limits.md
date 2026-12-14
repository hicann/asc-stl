# 精确宽度整数范围宏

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

头文件为 `<asc/std/cstdint>`。

N 指 8、16、32 或 64。宏给出精确 N 位整数类型的可表示范围。

## 声明

以下均为整型常量宏，不接收参数。宏名在预处理阶段直接使用；对应整数类型在 asc::std 命名空间中。

`INT8_MIN`, `INT8_MAX`, `UINT8_MAX`, `INT16_MIN`, `INT16_MAX`, `UINT16_MAX`, `INT32_MIN`, `INT32_MAX`, `UINT32_MAX`, `INT64_MIN`, `INT64_MAX`, `UINT64_MAX`

## 约束说明

每组含有符号最小值、有符号最大值和无符号最大值。无符号类型的最小值为 0，无单独的 UINT…_MIN 宏。

## 调用示例

### SIMT 编程：选择定宽压缩字段

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。为整数压缩挑选能无损保存各项的最小有符号定宽字段，以位数写入结果。输入本身是 `int64_t`，最后一种选择能容纳其全部范围。输入 `[-129,-128,127,128,32767,32768,INT32_MIN,INT64_MIN]` 得到 `[16,8,8,16,16,32,32,64]`。若编码字段为无符号，应检查非负性和相应的 `UINTN_MAX`。

```cpp
#include <asc/std/cstdint>

__global__ void pick_storage_width(const asc::std::int64_t* values, asc::std::uint8_t* widths, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto value = values[i];
    if (value >= INT8_MIN && value <= INT8_MAX) {
        widths[i] = 8;
    } else if (value >= INT16_MIN && value <= INT16_MAX) {
        widths[i] = 16;
    } else if (value >= INT32_MIN && value <= INT32_MAX) {
        widths[i] = 32;
    } else {
        widths[i] = 64;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
