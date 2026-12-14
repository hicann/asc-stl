# PRIdMAX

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

`PRIdMAX` 是 `printf` 输出 `intmax_t` 十进制数时使用的格式片段。在 950PR 上，将它与 `"%"` 拼接即可得到 `%ld`。

## 声明

未预定义该宏时，头文件在目标 LP64 配置中给出以下回退值。

```cpp
#ifndef PRIdMAX
#define PRIdMAX "ld"
#endif
```


## 约束说明

在 950PR 的 Host、SIMD 和 SIMT 配置下，`asc::std::intmax_t` 的实际类型都是 `long`（8 字节）。因此，头文件提供的格式片段是 `"ld"`，调用方在它前面加 `"%"` 即可得到 `%ld`。若先包含的系统头文件已经定义了 `PRIdMAX`，本头文件保留原定义。

## 调用示例

### SIMT 编程：打印一个采样点的有符号源索引

调试带边界填充的采样算子时，每个线程对应 `source` 中一个 `intmax_t` 源索引。只让全局编号等于 `selected` 的线程打印，便于查看越界哨兵 −1。`"%" PRIdMAX` 在编译时拼成与参数类型匹配的十进制格式。使用一维网格覆盖 `count` 个点，并启用设备调试输出。

例如 `source = [4, -1, 7]`、`selected = 1` 时，日志正文为 `source_index=-1`。若选中的编号超出范围，则没有该条日志。

```cpp
#include <asc/std/cinttypes>
#include "simt_api/asc_simt.h"
#include "utils/debug/asc_printf.h"

__global__ void trace_sample_index(const asc::std::intmax_t* source, unsigned count, unsigned selected)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count && i == selected) {
        printf("source_index=%" PRIdMAX "\n", source[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cinttypes.md)
