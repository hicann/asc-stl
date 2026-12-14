# asc::std::as_bytes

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

头文件路径为：`<asc/std/span>`。

`asc::std::as_bytes`把span转换为只读字节视图而不拥有存储。

标准语义参考：[cppreference `span`](https://en.cppreference.com/w/cpp/header/span)。

## 函数原型

```cpp
namespace asc::std {
template<class T, size_t Extent>
constexpr auto as_bytes(span<T, Extent> value) noexcept
    -> span<const byte, Extent == dynamic_extent ? dynamic_extent : Extent * sizeof(T)>;
}
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | span的元素类型；字节视图长度按元素个数与sizeof(T)计算。 |
| `Extent` | span的编译期元素数量；为dynamic_extent时字节视图长度也为动态。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待转换的源span；其元素存储被重解释为只读字节（`span<const byte>`），不复制元素。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `span<const byte, N>` | 字节视图与输入共享存储，长度为 `value.size_bytes()`。 |

## 约束说明

参数 `value` 可以是固定或动态长度的视图。固定长度时，返回类型中的 `N` 为 `Extent * sizeof(T)`；动态长度时为 `dynamic_extent`。底层数组须在使用字节视图期间保持有效。 支持只读或可写的源元素；元素不能是 `volatile`。

## 调用示例

### SIMD 编程

每行输入含一个 32 位描述字和一个期望的异或校验值，输出是该行 8 个 unsigned 掩码元素。每核先把描述字读入控制段的局部数组，通过 as_bytes 读取对象表示并对四个字节异或。校验一致时向量函数将该行掩码填 1，否则填 0。描述字 0x04030201 的校验值为 4，与字节序无关。输入两组 [0x04030201, 4]、[0x04030201, 0] 时，前 8 个输出为 1，后 8 个为 0。

一行启动一个向量核，count 为输出行数。输入、输出使用独立且 32 字节对齐的 GM 缓冲区。

```cpp
#include <asc/std/span>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_checksum_mask(__ubuf__ unsigned* dst, unsigned value)
{
    unsigned active_count = 8;
    vector_bool mask = asc_update_mask_b32(active_count);
    vector_uint32_t v;
    asc_duplicate_scalar(v, value, mask);
    asc_storealign(dst, v, mask);
}

__global__ __vector__ void verify_tile_headers(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const unsigned descriptor[] = {input[2 * row]};
    const auto bytes = asc::std::as_bytes(asc::std::span(descriptor));
    unsigned checksum = 0;
    for (auto b : bytes) {
        checksum ^= asc::std::to_integer<unsigned>(b);
    }
    __ubuf__ unsigned mask[8];
    fill_checksum_mask(mask, checksum == input[2 * row + 1] ? 1u : 0u);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, mask, sizeof(mask));
    asc_sync();
}
```

### SIMT 编程

每线程检查一个 32 位打包标志字。通过只读动态 span 的字节视图统计非零字节个数。对 0x0000ff00 和 0x12003456，输出分别为 1 和 3，大小端顺序不影响计数。

使用一维网格，线程数至少为 `count`。输入输出缓冲区独立，分别容纳上述各组的全部元素。

```cpp
#include <asc/std/span>

__global__ void count_set_bytes(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::span<const unsigned> word(input + i, 1);
    const auto bytes = asc::std::as_bytes(word);
    unsigned nonzero = 0;
    for (auto b : bytes) {
        nonzero += b != asc::std::byte{0};
    }
    output[i] = nonzero;
}
```

## 关联API

- [本头文件的接口列表](asc_std_span.md)
