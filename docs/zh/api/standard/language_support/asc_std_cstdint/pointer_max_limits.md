# 指针整数与最大宽度整数范围宏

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

INTPTR 与 UINTPTR 宏界定能够保存 void 指针往返转换值的整数类型；INTMAX 与 UINTMAX 宏界定该目标的标准最大宽度整数类型。

## 声明

以下均为整型常量宏，不接收参数。宏名在预处理阶段直接使用；对应整数类型在 asc::std 命名空间中。

`INTPTR_MIN`, `INTPTR_MAX`, `UINTPTR_MAX`, `INTMAX_MIN`, `INTMAX_MAX`, `UINTMAX_MAX`

## 约束说明

整数范围不能说明某个整数对应有效地址。只有来自有效指针的合适往返转换用于还原原指针。

## 调用示例

### SIMT 编程：检查描述符字段宽度

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。描述符转换前检查非负偏移可写入哪些整数字段。结果的第 0 位表示可写入 `intptr_t`，第 1 位表示可写入 `uintptr_t`。输入为 `uintmax_t`，能容纳两种非负上界。在 950PR 上，输入 `[0,INTPTR_MAX,UINTPTR_MAX,UINTMAX_MAX]` 得到 `[3,3,2,2]`。该判断仅用于字段编码，不创建或解引用地址。

```cpp
#include <asc/std/cstdint>

__global__ void check_offset_fields(const asc::std::uintmax_t* offsets, asc::std::uint8_t* formats, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto offset = offsets[i];
    const unsigned signed_ok = offset <= static_cast<asc::std::uintmax_t>(INTPTR_MAX);
    const unsigned unsigned_ok = offset <= UINTPTR_MAX;
    formats[i] = static_cast<asc::std::uint8_t>(signed_ok | (unsigned_ok << 1));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
