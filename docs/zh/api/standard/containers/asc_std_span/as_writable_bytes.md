# asc::std::as_writable_bytes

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

`asc::std::as_writable_bytes`把可写span转换为可写字节视图而不拥有存储。

标准语义参考：[cppreference `span`](https://en.cppreference.com/w/cpp/header/span)。

## 函数原型

```cpp
namespace asc::std {
template<class T, size_t Extent>
constexpr auto as_writable_bytes(span<T, Extent> value) noexcept
    -> span<byte, Extent == dynamic_extent ? dynamic_extent : Extent * sizeof(T)>;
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
| `value` | 输入 | 待转换的源span；其元素存储被重解释为可写字节（`span<byte>`），通过字节视图写入即修改源元素。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `span<byte, N>` | 字节视图与输入共享存储，长度为 `value.size_bytes()`。 |

## 约束说明

参数 `value` 可以是固定或动态长度的视图。固定长度时，返回类型中的 `N` 为 `Extent * sizeof(T)`；动态长度时为 `dynamic_extent`。底层数组须在使用字节视图期间保持有效。元素类型含 `const` 或 `volatile` 限定时，此函数不参与重载决议。

## 调用示例

### SIMD 编程

每核读一个 0 到 255 的填充值，借助可写字节视图将它写入局部 unsigned 的全部四个字节，再把这个 32 位模式填满输出行。每行输出 8 个 unsigned。输入 [0x7f, 0] 时，第 0 行重复 0x7f7f7f7f，第 1 行全为 0。字节视图操作的是控制段局部对象。

一行启动一个向量核，count 为输出行数。输入、输出使用独立且 32 字节对齐的 GM 缓冲区。

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_padding(__ubuf__ unsigned* dst, unsigned value)
{
    unsigned active_count = 8;
    vector_bool mask = asc_update_mask_b32(active_count);
    vector_uint32_t v;
    asc_duplicate_scalar(v, value, mask);
    asc_storealign(dst, v, mask);
}

__global__ __vector__ void make_byte_padding(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    unsigned pattern[] = {0};
    const asc::std::span<unsigned, 1> word(pattern);
    auto bytes = asc::std::as_writable_bytes(word);
    const auto pad = static_cast<asc::std::byte>(input[row]);
    for (auto& b : bytes) {
        b = pad;
    }
    __ubuf__ unsigned staging[8];
    fill_padding(staging, pattern[0]);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, staging, sizeof(staging));
    asc_sync();
}
```

### SIMT 编程

每线程把一个打包标志字的四个字节分别转为二进制掩码。将输入字复制到对应的输出位置，用动态 span 查看这个输出字并转为可写字节视图，把非零字节替换为 0xff，零字节保留为零。输入 [0x12003400, 0x00000001] 得到 [0xff00ff00, 0x000000ff]。

使用一维网格，线程数至少为 `count`。输入输出缓冲区独立，分别容纳上述各组的全部元素。

```cpp
#include <asc/std/span>

__global__ void expand_flag_bytes(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = input[i];
    const asc::std::span<unsigned> word(output + i, 1);
    auto bytes = asc::std::as_writable_bytes(word);
    for (auto& b : bytes) {
        if (b != asc::std::byte{0}) {
            b = asc::std::byte{0xff};
        }
    }
}
```

### 只读元素（预期编译失败）

元素带 const 时，as_writable_bytes 拒绝创建可以写入其对象表示的视图。

```cpp
#include <asc/std/span>

__global__ __vector__ void rejected_const_bytes(__gm__ unsigned* output)
{
    const unsigned value[] = {7};
    auto bytes = asc::std::as_writable_bytes(asc::std::span(value));
    output[0] = bytes.size();
}
```

## 关联API

- [本头文件的接口列表](asc_std_span.md)
