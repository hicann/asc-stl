# asc::std::is_sufficiently_aligned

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

`asc::std::is_sufficiently_aligned`判断指针是否满足指定编译期对齐要求。

标准语义参考：[cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory)。

## 函数原型

```cpp
namespace asc::std {
template<size_t ByteAlignment, class ElementType> [[nodiscard]] bool is_sufficiently_aligned(ElementType* pointer) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `ByteAlignment` | 所要求的字节对齐，须满足下述编译期有效性条件。 |
| `ElementType` | 视图访问的元素类型，决定读取、变换和返回值的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `pointer` | 输入 | 仅检查地址是否满足ByteAlignment指定的字节对齐；不读取指向的对象，也不调整该地址。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 条件成立时返回`true`，否则返回`false`。 |

## 约束说明

- 本重载只接受原始对象指针`ElementType*`，不接受fancy pointer对象。
- `ByteAlignment`须为2的非负整数次幂；当元素类型非void时还须不小于`alignof(ElementType)`。
- 只检查地址数值是否满足指定字节对齐；不读取对象，也不保证该地址有足够存储或存在存活对象。

## 调用示例

### SIMD 编程：读取对齐的分块元数据

先验证实际对齐，再使用 16 字节对齐的局部数组。第二个 int 与首地址相距一个元素。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace is_sufficiently_aligned_record_simd_detail {
__aicore__ int valid_length(int a, int b)
{
    alignas(16) int words[4] = {a, b, 0, 0};
    if (!asc::std::is_sufficiently_aligned<16>(words) ||
        asc::std::is_sufficiently_aligned<16>(words + 1)) { return -1; }
    const int* aligned = asc::std::assume_aligned<16>(static_cast<const int*>(words));
    return aligned[0] + aligned[1];
}
}

__global__ __vector__ void is_sufficiently_aligned_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = is_sufficiently_aligned_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT 编程：读取对齐的分块元数据

先验证实际对齐，再使用 16 字节对齐的局部数组。第二个 int 与首地址相距一个元素。每个线程写出自身分块的有效长度。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程独立管理自身局部存储。 每块输入为相邻的两个非负长度，输出与输入分开存放。

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace is_sufficiently_aligned_record_simt_detail {
CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    alignas(16) int words[4] = {a, b, 0, 0};
    if (!asc::std::is_sufficiently_aligned<16>(words) ||
        asc::std::is_sufficiently_aligned<16>(words + 1)) { return -1; }
    const int* aligned = asc::std::assume_aligned<16>(static_cast<const int*>(words));
    return aligned[0] + aligned[1];
}
}

__global__ void is_sufficiently_aligned_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = is_sufficiently_aligned_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_memory.md)
