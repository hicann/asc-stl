# asc::std::bitset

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

头文件路径为：`<asc/std/bitset>`。

`asc::std::bitset`在对象内保存固定数量的位并提供查询和位运算。

标准语义参考：[cppreference `bitset`](https://en.cppreference.com/w/cpp/header/bitset)。

## 声明

```cpp
namespace asc::std {
template<size_t Size> class bitset;
} // namespace asc::std
```

## 约束说明

- 支持默认构造和unsigned long long构造。
- `operator[]`不进行边界检查。
- 提供整组set、reset、flip，位运算、移位、状态检查、计数和容量查询。

开启异常的纯 Host 可以按位置调用 [`set`](bitset_set_position.md)、[`reset`](bitset_reset_position.md)、[`flip`](bitset_flip_position.md) 和 [`test`](bitset_test.md)。设备侧仍可使用位下标和已有整组操作。

## 调用示例

### SIMT

每线程读取一行两个无符号字，仅使用各字低 8 位，位 0 对应通道 0。计数得到本行可调度的通道数。 输入 (15,6)、(255,255)、(0,1) 得到 [2, 8, 0]。

```cpp
#include <asc/std/bitset>
#include <asc/std/cstddef>

__global__ void channels_bitset(const unsigned* input, unsigned* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Channels = asc::std::bitset<8>;
    const Channels requested(input[2 * row]);
    const Channels available(input[2 * row + 1]);
    Channels selected = requested & available;
    output[row] = static_cast<unsigned>(selected.count());
}
```

### SIMD

每核合并八通道的请求和可用掩码，将有效通道数广播到 8 个消费分片。输入 (15,6)、(255,255)、(0,1) 分别输出 8 个 2、8、0。输出按 32 字节对齐。

```cpp
#include <asc/std/bitset>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__simd_vf__ inline void write_counts(__ubuf__ unsigned* dst, unsigned active)
{
    unsigned lanes = 8;
    vector_bool mask = asc_update_mask_b32(lanes);
    vector_uint32_t value;
    asc_duplicate_scalar(value, active, mask);
    asc_storealign(dst, value, mask);
}

__global__ __vector__ void broadcast_channel_count(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    using Channels = asc::std::bitset<8>;
    const Channels requested(input[2 * row]);
    const Channels available(input[2 * row + 1]);
    Channels selected = requested & available;
    __ubuf__ unsigned counts[8];
    write_counts(counts, static_cast<unsigned>(selected.count()));
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, counts, sizeof(counts));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_bitset.md)
