# asc::std::align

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

`asc::std::align`在调用方提供的存储区中寻找满足大小与对齐要求的位置。

标准语义参考：[cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory)。

## 函数原型

```cpp
namespace asc::std {
void* align(size_t alignment, size_t size, void*& pointer, size_t& space) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `alignment` | 输入 | 字节对齐值，须为2的非负整数次幂，例如1、2、4、8。 |
| `size` | 输入 | 在对齐后地址处所需的连续字节数。 |
| `pointer` | 输入/输出 | 输入为可用缓冲区的起点；成功时推进到满足alignment的地址，同时相应减少space，失败时保持两者不变。 |
| `space` | 输入/输出 | 输入为从`pointer`起可用的连续字节数；成功时只扣除起点对齐所消耗的填充字节，不扣除`size`。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `void *` | 返回满足所需对齐的存储地址；空间不足时返回空指针。 |

## 约束说明

- 调用方须提供从`pointer`起至少`space`字节的有效连续存储；本接口不分配内存，也不构造对象。
- `alignment`无效、`pointer`为空、地址取整溢出或剩余空间不足时返回`nullptr`，保持`pointer`和`space`不变。
- 成功时返回对齐后的地址，同时更新`pointer`；`space`仅减去对齐填充字节。

## 调用示例

### SIMD 编程：在工作区中对齐分块描述符

从未对齐的偏移开始预留 16 字节对齐的存储。空间不足时指针和容量保持原值。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace align_record_simd_detail {
__aicore__ int valid_length(int a, int b)
{
    alignas(16) unsigned char bytes[32]{};
    void* cursor = bytes + 1;
    asc::std::size_t remaining = 31;
    if (asc::std::align(16, sizeof(int), cursor, remaining) == nullptr) { return -1; }
    int* tile = asc::std::construct_at(static_cast<int*>(cursor), a + b);
    void* short_cursor = bytes + 1;
    asc::std::size_t short_space = 1;
    const bool refused = !asc::std::align(16, sizeof(int), short_cursor, short_space);
    const int result = refused && short_cursor == bytes + 1 && short_space == 1 ? *tile : -1;
    asc::std::destroy_at(tile);
    return result;
}
}

__global__ __vector__ void align_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = align_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT 编程：在工作区中对齐分块描述符

从未对齐的偏移开始预留 16 字节对齐的存储。空间不足时指针和容量保持原值。每个线程写出自身分块的有效长度。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程独立管理自身局部存储。 每块输入为相邻的两个非负长度，输出与输入分开存放。

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace align_record_simt_detail {
CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    alignas(16) unsigned char bytes[32]{};
    void* cursor = bytes + 1;
    asc::std::size_t remaining = 31;
    if (asc::std::align(16, sizeof(int), cursor, remaining) == nullptr) { return -1; }
    int* tile = asc::std::construct_at(static_cast<int*>(cursor), a + b);
    void* short_cursor = bytes + 1;
    asc::std::size_t short_space = 1;
    const bool refused = !asc::std::align(16, sizeof(int), short_cursor, short_space);
    const int result = refused && short_cursor == bytes + 1 && short_space == 1 ? *tile : -1;
    asc::std::destroy_at(tile);
    return result;
}
}

__global__ void align_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = align_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_memory.md)
