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

头文件为 `<asc/std/cstring>`。

`asc::std::size_t` 是 sizeof 表达式的无符号整数类型。memcpy、memmove 和 memset 的长度参数以字节为单位；strlen 返回终止符之前的字符数。

## 声明

```cpp
namespace asc::std {
using size_t = decltype(sizeof(0));
}
```

## 约束说明

从更宽的类型或带符号值转换前，应检查值能否用 size_t 表示。底层整数类型由目标平台决定。

## 调用示例

### SIMT 编程：生成定长槽位的有效字节数

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。每条四字节记录的首字节声明载荷长度，实际槽位仅剩三字节。将待复制长度保存为 `asc::std::size_t`，使下游可以直接作为字节计数传给 `memcpy`。声明长度 `[0,3,8]` 对应安全长度 `[0,3,3]`。

```cpp
#include <asc/std/cstring>

__global__ void slot_payload_sizes(const unsigned char* records, asc::std::size_t* bytes, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto row = records + 4 * i;
    const asc::std::size_t declared = row[0];
    constexpr asc::std::size_t capacity = 3;
    bytes[i] = declared < capacity ? declared : capacity;
}
```

### SIMD 编程：选择完整图像行搬运

行选择算子每行 8 个 `float`，即 32 字节。每个核从 `indices` 取得有效输入行号，用 `size_t` 换算成元素偏移，再把完整行经 UB 搬到输出的当前行。输入和输出互不重叠且按 32 字节对齐。输入三行分别全为 1、2、3，启动两核且索引为 `[2,0]` 时，输出两行分别全为 3、1。

```cpp
#include <asc/std/cstring>
#include "c_api/asc_simd.h"

__global__ __vector__ void select_rows(__gm__ float* input, __gm__ unsigned* indices, __gm__ float* output)
{
    asc_init();
    constexpr asc::std::size_t width = 8;
    const asc::std::size_t row = block_idx;
    const asc::std::size_t first = static_cast<asc::std::size_t>(indices[row]) * width;
    __ubuf__ float values[width];
    asc_copy_gm2ub(values, input + first, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + row * width, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
