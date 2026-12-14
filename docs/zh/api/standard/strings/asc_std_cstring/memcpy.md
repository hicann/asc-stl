# asc::std::memcpy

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

头文件路径为：`<asc/std/cstring>`。

`asc::std::memcpy`在非重叠内存区之间复制指定字节数。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
template<int = 0> void* memcpy(void* destination, const void* source, size_t count) noexcept;
} // namespace asc::std
```

设备侧提供上述函数模板，可直接写 `asc::std::memcpy(dst, src, count)`。在使用 GCC 9 或更早版本的Host 应用中，头文件引入系统的 `::memcpy`，此时使用普通函数调用形式。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| 未命名int参数 | 默认0，仅参与模板重载排序，不表示待复制对象类型；调用方通常无需提供。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输出 | 可写的 void* 首地址，从此处开始至少容纳 count 个字节。 |
| `source` | 输入 | 可读的 const void* 首地址，从此处开始至少有 count 个字节可读。 |
| `count` | 输入 | 操作的字节数；不随源对象或目标对象的类型大小自动换算。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `void *` | 返回目标缓冲区的起始指针。 |

## 约束说明

- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 两个范围必须有效且互不重叠。复制按字节数进行，遇到零字节也会继续。两个内存区可能重叠时使用 `memmove`。

## 调用示例

### SIMT 编程：读取未对齐的特征编号

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。记录由一个标志字节和一个按设备字节序存放的 32 位无符号编号组成。字段可能未按 4 字节对齐，将其字节复制到独立的局部 `unsigned` 对象后再取值。950PR 为小端，输入 `[1,0x34,0x12,0,0]` 得到编号 4660。输入和输出缓冲区相互独立。

```cpp
#include <asc/std/cstring>

__global__ void extract_feature_id(const unsigned char* packets, unsigned* feature_ids, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto field = packets + 5 * i + 1;
    unsigned feature_id = 0;
    asc::std::memcpy(&feature_id, field, sizeof(feature_id));
    feature_ids[i] = feature_id;
}
```

### SIMD 编程：解码分块增益

分块元数据以 32 位 IEEE 754 位型传入每个增益。控制段用 `memcpy` 将局部整数对象的四个字节复制到局部 `float` 对象，保留位型，然后用小写向量接口逐元素缩放八个采样值。每个核负责 8 个 `float`，输入与输出独立，按 32 字节对齐。若每项输入为 3，两个块的增益位型分别为 `0x3F800000` 和 `0x40000000`，输出块分别全为 3 和 6。

```cpp
#include <asc/std/cstring>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void decode_tile_gain(__gm__ float* input, __gm__ unsigned* gain_bits,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned bits = gain_bits[tile];
    float gain;
    asc::std::memcpy(&gain, &bits, sizeof(gain));
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
