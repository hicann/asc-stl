# asc::std::imaxdiv_t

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

`asc::std::imaxdiv_t` 是 `imaxdiv` 的返回类型。`quot` 保存商，`rem` 保存余数，两个字段均为 `intmax_t`。

## 声明

```cpp
namespace asc::std {
struct imaxdiv_t {
    intmax_t quot;
    intmax_t rem;
};
} // namespace asc::std
```

## 约束说明

quot 保存向零截断的商；rem 保存带符号余数。对可表示的商与非零除数，两者可按 quot × denominator + rem 还原被除数。

## 调用示例

### SIMD 编程：重排二维网格中的数据块

输入是两行三列的数据块，每块有 8 个连续的 `float`。启动 6 个向量核，各负责一个输入块。核在控制段把自己的块号除以 3，`asc::std::imaxdiv_t` 的 `quot` 是原来的行号，`rem` 是列号。输出改为三行两列，块号变为 `rem * 2 + quot`。接着通过 UB 将整块搬到该位置。

`input` 和 `output` 是独立且 32 字节对齐的 GM 缓冲区，各有 48 个 `float`。若输入块依次为 A、B、C、D、E、F，输出块依次为 A、D、B、E、C、F；块内的 8 个值保留原顺序。

```cpp
#include <asc/std/cinttypes>
#include "c_api/asc_simd.h"

__global__ __vector__ void transpose_tile_grid(__gm__ float* input, __gm__ float* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    const asc::std::imaxdiv_t cell = asc::std::imaxdiv(tile, 3);
    const auto target = cell.rem * 2 + cell.quot;

    __ubuf__ float values[tile_size];
    asc_copy_gm2ub(values, input + tile * tile_size, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + target * tile_size, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [SIMT 线程使用同一结果类型的 quot 和 rem 定位单个像素。](imaxdiv.md)
- [本头文件的接口列表](asc_std_cinttypes.md)
