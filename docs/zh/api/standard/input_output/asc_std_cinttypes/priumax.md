# PRIuMAX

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

头文件为 `<asc/std/cinttypes>`。

`PRIuMAX` 是 `printf` 输出 `uintmax_t` 十进制数时使用的格式片段。在 950PR 上，将它与 `"%"` 拼接即可得到 `%lu`。

## 声明

未预定义该宏时，头文件在目标 LP64 配置中给出以下回退值。

```cpp
#ifndef PRIuMAX
#define PRIuMAX "lu"
#endif
```


## 约束说明

在 950PR 的 Host、SIMD 和 SIMT 配置下，`asc::std::uintmax_t` 的实际类型都是 `unsigned long`（8 字节）。因此，头文件提供的格式片段是 `"lu"`，调用方在它前面加 `"%"` 即可得到 `%lu`。若先包含的系统头文件已经定义了 `PRIuMAX`，本头文件保留原定义。

## 调用示例

### SIMD 编程：打印布局中的无符号字节偏移

调试张量布局时，用一个向量核在控制段打印指定行的起始字节偏移。`row` 和 `row_stride_bytes` 均为 32 位无符号数，先转换为 `uintmax_t` 再乘。将 `PRIuMAX` 与前面的百分号拼接，设备的 `printf` 便能输出完整的十进制偏移。

启用设备调试输出并启动一个核。行号为 65537、行间距为 65536 字节时，日志正文为 `row_offset=4295032832`。

```cpp
#include <asc/std/cinttypes>
#include "utils/debug/asc_printf.h"

__global__ __vector__ void trace_row_pitch(unsigned row, unsigned row_stride_bytes)
{
    const asc::std::uintmax_t offset = static_cast<asc::std::uintmax_t>(row) * row_stride_bytes;
    printf("row_offset=%" PRIuMAX "\n", offset);
}
```

## 关联API

- [用 SIMT 线程批量生成 64 位行偏移。](uintmax_t.md)
- [本头文件的接口列表](asc_std_cinttypes.md)
