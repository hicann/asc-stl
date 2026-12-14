# asc::std::memset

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

`asc::std::memset`把指定数量的字节写成同一个字节值。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
void* memset(void* destination, int value, size_t count) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输出 | 可写的 void* 首地址，从此处开始至少容纳 count 个字节。 |
| `value` | 输入 | 写入每个字节的字节值；转换为unsigned char后写入。 |
| `count` | 输入 | 操作的字节数；不随源对象或目标对象的类型大小自动换算。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `void *` | 返回目标缓冲区的起始指针。 |

## 约束说明

- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 目标范围须可写且容纳count字节；value先转换为unsigned char后逐字节写入。

## 调用示例

### SIMT 编程：按有效长度生成注意力掩码

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。每个输入长度生成一行 8 字节掩码，有效前缀填 `0xFF`，其余字节填 0。长度先截到 8，避免填到下一行。长度 `[0,3,8]` 分别得到全零、前三字节为 255、全 255 的三行。填充长度的单位是字节。

```cpp
#include <asc/std/cstring>

__global__ void make_attention_prefix(const unsigned char* valid_lengths, unsigned char* masks, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    auto row = masks + 8 * i;
    const unsigned length = valid_lengths[i] < 8 ? valid_lengths[i] : 8;
    asc::std::memset(row, 0xff, length);
    asc::std::memset(row + length, 0, 8 - length);
}
```

### SIMD 编程：展开逐块填充字节

压缩掩码为每个块保存一个字节。控制段用 `memset` 将该字节填入局部 32 位字的四个字节，向量函数再广播八个这样的字并写回 32 字节。输出用独立、32 字节对齐的 `unsigned` 缓冲区存储，每个核写八个字。两个块的填充值分别为 `0x25` 和 `0xFF` 时，输出每块分别重复 `0x25252525` 和 `0xFFFFFFFF`。

```cpp
#include <asc/std/cstring>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_mask_words(__ubuf__ unsigned* tile, unsigned pattern)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_uint32_t values;
    asc_duplicate_scalar(values, pattern, active);
    asc_storealign(tile, values, active);
}

__global__ __vector__ void expand_fill_mask(__gm__ unsigned char* codes, __gm__ unsigned* output)
{
    asc_init();
    const unsigned tile = block_idx;
    unsigned pattern;
    asc::std::memset(&pattern, codes[tile], sizeof(pattern));
    __ubuf__ unsigned values[8];
    fill_mask_words(values, pattern);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
