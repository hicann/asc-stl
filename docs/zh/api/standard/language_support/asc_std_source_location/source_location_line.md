# asc::std::source_location::line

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

头文件路径为：`<asc/std/source_location>`。

`asc::std::source_location::line`返回源代码位置的行号。

标准语义参考：[cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location)。

## 函数原型

所属类型：[`asc::std::source_location`](source_location.md)。

```cpp
[[nodiscard]] constexpr uint_least32_t line() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `uint_least32_t` | 返回源代码位置的行号。 |

## 约束说明

默认构造的位置返回 0。`current` 的第三个实参指定行号；省略时，支持行号内建函数的编译器记录调用所在的行。

## 调用示例

### SIMT · 标出直方图计数截断的源码行

输入计数为非负整数。输出计数和诊断各占一个无符号整数。`[4, 255, 300]` 得到计数 `[4, 255, 255]`、行号 `[0, 0, L]`，`L` 是定义 `upper_limit` 的行号。使用一维网格覆盖 `count` 条记录，输入与各输出缓冲区独立。

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

__global__ void trace_clipped_bins(const int* values, unsigned* bins, unsigned* lines, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr auto upper_limit = asc::std::source_location::current();
    const bool clipped = values[i] > 255;
    bins[i] = static_cast<unsigned>(clipped ? 255 : values[i]);
    lines[i] = clipped ? upper_limit.line() : 0;
}
```

### SIMD · 为越界分块写出诊断记录

每个向量核审核一个 8 元素分块，随后以一次 32 字节搬运写出分块号、宽度、输入总长和诊断行号，余下 4 个字填零。分配 `32 × count` 字节并按 32 字节对齐，启动 `count` 个核。总长为 12、分块数为 2 时，记录前四项为 `[0, 8, 12, 0]` 和 `[1, 8, 12, L]`。`L` 指向范围检查的标记行。

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void emit_tile_range(__gm__ unsigned* records, unsigned elements, unsigned count)
{
    asc_init();
    const auto tile = static_cast<unsigned>(block_idx);
    if (tile >= count) {
        return;
    }
    constexpr auto range_check = asc::std::source_location::current();
    __ubuf__ unsigned entry[8];
    entry[0] = tile;
    entry[1] = 8;
    entry[2] = elements;
    entry[3] = tile >= elements / 8 ? range_check.line() : 0;
    for (unsigned j = 4; j < 8; ++j) {
        entry[j] = 0;
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(records + 8 * static_cast<asc::std::size_t>(tile), entry, sizeof(entry));
    asc_sync();
}
```

## 关联API

- [`asc::std::source_location`](source_location.md)
- [本头文件的接口列表](asc_std_source_location.md)
