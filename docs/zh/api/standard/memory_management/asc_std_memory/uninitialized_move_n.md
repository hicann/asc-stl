# asc::std::uninitialized_move_n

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

头文件路径为：`<asc/std/memory>`。

`asc::std::uninitialized_move_n`从`first`起移动最多`count`个对象，在`result`起始的未初始化存储逐个构造对象，并返回输入和输出各自的末尾。非正计数不构造对象。

## 函数原型

```cpp
namespace asc::std {
template<class InputIterator, class Size, class ForwardIterator> pair<InputIterator, ForwardIterator> uninitialized_move_n(InputIterator first, Size count, ForwardIterator result);
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 读取输入范围元素的迭代器类型；须满足原型要求的遍历能力。 |
| `Size` | 元素计数的整数类型。 |
| `ForwardIterator` | 遍历未初始化输出存储的前向迭代器类型。其复制、递增、比较和解引用操作须不抛出异常。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `count` | 输入 | 参与操作的元素数量。 |
| `result` | 输出 | 指向未初始化目标存储的起始位置。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `pair<InputIterator, ForwardIterator>` | `first`成员是完成移动后的输入迭代器，`second`成员是已构造输出范围的尾后迭代器；两者分别属于输入与输出范围。 |

## 约束说明

- 支持在混合 SIMT 的向量函数（VF）中直接调用。迭代器操作和元素的构造、销毁也须可在 VF 中执行。
- 存储由调用方提供并满足对齐要求。
- 在启用异常的 Host 上，若对象构造或输入迭代器递增抛出异常，函数销毁已构造的目标对象并传播异常。Device 上的相关操作须不抛出异常。

## 调用示例

### SIMD 编程：构建分块暂存值

将两个仅移动的分块记录移入未初始化存储，检查源记录已转为空状态。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace uninitialized_move_n_record_simd_detail {
struct Item {
    int length;
    __aicore__ explicit Item(int value) : length(value) {}
    __aicore__ Item(Item&& other) noexcept : length(other.length) { other.length = 0; }
};

__aicore__ int valid_length(int a, int b)
{
    Item source[2] = {Item(a), Item(b)};
    alignas(Item) unsigned char bytes[2 * sizeof(Item)];
    auto* dst = reinterpret_cast<Item*>(bytes);
    auto end = asc::std::uninitialized_move_n(source, 2, dst);
    const bool complete = end.first == source + 2 && end.second == dst + 2;
    const int result = complete && source[0].length == 0 && source[1].length == 0 ? dst[0].length + dst[1].length : -1;
    asc::std::destroy_n(dst, 2);
    return result;
}
}

__global__ __vector__ void uninitialized_move_n_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = uninitialized_move_n_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
    if (count <= 0 || count > 8) { return; }

    __ubuf__ int values[8];
    const unsigned bytes = static_cast<unsigned>(count) * sizeof(int);
    asc_copy_gm2ub_align(values, input + 8 * row, bytes);
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + 8 * row, values, bytes);
    asc_sync();
}
```

### SIMT 编程：构建分块暂存值

将两个仅移动的分块记录移入未初始化存储，检查源记录已转为空状态。每个线程写出自身分块的有效长度。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程独立管理自身局部存储。 每块输入为相邻的两个非负长度，输出与输入分开存放。

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace uninitialized_move_n_record_simt_detail {
struct Item {
    int length;
    asc_stl_lib_simt_api explicit Item(int value) : length(value) {}
    asc_stl_lib_simt_api Item(Item&& other) noexcept : length(other.length) { other.length = 0; }
};

asc_stl_lib_simt_api int valid_length(int a, int b)
{
    Item source[2] = {Item(a), Item(b)};
    alignas(Item) unsigned char bytes[2 * sizeof(Item)];
    auto* dst = reinterpret_cast<Item*>(bytes);
    auto end = asc::std::uninitialized_move_n(source, 2, dst);
    const bool complete = end.first == source + 2 && end.second == dst + 2;
    const int result = complete && source[0].length == 0 && source[1].length == 0 ? dst[0].length + dst[1].length : -1;
    asc::std::destroy_n(dst, 2);
    return result;
}
}

__global__ void uninitialized_move_n_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = uninitialized_move_n_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_memory.md)
