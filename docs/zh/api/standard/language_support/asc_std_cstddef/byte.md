# asc::std::byte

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

头文件路径为：`<asc/std/cstddef>`。

`asc::std::byte`定义不带算术含义的单字节值类型。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 声明

```cpp
namespace asc::std {
enum class byte : unsigned char {};
}
```

## 约束说明

byte 是以 unsigned char 为底层类型的枚举。可按位操作；需要整数值时显式使用 to_integer。

## 调用示例

### SIMT 编程：解开一个像素的标志字节

每个像素有一个原始字节。最低位标记像素是否有效，第 1 位标记是否饱和。每个线程将一个输入字节读为 `asc::std::byte`，有效且未饱和时写 1，其余写 0。输入 `[0x01, 0x03, 0x00, 0x81]` 得到 `[1, 0, 0, 1]`。

按一维网格启动至少 `count` 个线程。输入有 `count` 个元素，输出有 `count` 个元素，两者使用独立缓冲区。

```cpp
#include <asc/std/cstddef>

__global__ void decode_pixel_flags(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::byte flags{input[i]};
    const asc::std::byte relevant = flags & asc::std::byte{0x03};
    output[i] = relevant == asc::std::byte{0x01} ? 1 : 0;
}
```

### SIMD 编程：用一个标志字节选择要搬运的块

最多 8 个核各负责一块，每块 8 个 `unsigned`。输入与预置为零的输出均按 32 字节对齐，二者互不重叠。控制段将 `selected` 解释为位图，只有对应位为 1 的核才搬运本块。启动 3 个核并传入 `0x05` 时，第 0、2 块得到输入值，第 1 块保留零。

```cpp
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_selected_tiles(__gm__ unsigned* input, __gm__ unsigned* output,
                                              unsigned char selected)
{
    asc_init();
    const unsigned tile = block_idx;
    const asc::std::byte enabled{selected};
    if (tile >= 8 || (enabled & (asc::std::byte{1} << tile)) == asc::std::byte{}) {
        return;
    }
    constexpr unsigned width = 8;
    __ubuf__ unsigned row[width];
    asc_copy_gm2ub(row, input + tile * width, sizeof(row));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * width, row, sizeof(row));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
