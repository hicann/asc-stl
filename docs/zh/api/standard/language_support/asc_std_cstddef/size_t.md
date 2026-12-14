# asc::std::size_t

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

头文件路径为：`<asc/std/cstddef>`、`<asc/std/cuchar>`、`<asc/std/cwchar>`。

`asc::std::size_t` sizeof 的无符号整数结果类型，表示对象占用的字节数。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 声明

```cpp
namespace asc::std {
using ::size_t;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/cstddef>`、`<asc/std/cuchar>`、`<asc/std/cwchar>`。

## 约束说明

从更宽的类型或带符号值转换前，应检查值能否用 size_t 表示。底层整数类型由目标平台决定。

## 调用示例

### SIMT 编程：计算二维张量的行偏移

输入为连续的 `count × 3` 整数张量。每个线程读取一行的最后一列，行偏移按元素计。`i` 在乘以行宽之前已转换为 `asc::std::size_t`，从而以地址大小的整数计算偏移。输入两行 `[1, 3, 5]`、`[2, 4, 8]`，输出 `[5, 8]`。

按一维网格启动至少 `count` 个线程。输入有 `3 × count` 个元素，输出有 `count` 个元素，两者使用独立缓冲区。

```cpp
#include <asc/std/cstddef>

__global__ void read_last_column(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr asc::std::size_t width = 3;
    const asc::std::size_t base = i * width;
    output[i] = input[base + width - 1];
}
```

### SIMD 编程：按行搬运固定宽度的特征

启动一核对应一行，每行是 8 个连续的 `unsigned`。输入、输出各有 `rows × 8` 个元素，起始地址 32 字节对齐且互不重叠。控制段用 `size_t` 算出行首元素偏移；搬运接口需要字节数，因此传入 `sizeof(tile)`。若输入两行为 `10…17`、`18…25`，输出依次保留这两行。

```cpp
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_feature_rows(__gm__ unsigned* input, __gm__ unsigned* output, unsigned rows)
{
    asc_init();
    const asc::std::size_t row = block_idx;
    if (row >= rows) {
        return;
    }
    constexpr asc::std::size_t width = 8;
    const asc::std::size_t offset = row * width;
    __ubuf__ unsigned tile[width];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
