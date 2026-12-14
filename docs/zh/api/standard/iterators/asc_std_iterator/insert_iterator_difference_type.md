# asc::std::insert_iterator::difference_type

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

头文件路径为：`<asc/std/iterator>`。

`asc::std::insert_iterator::difference_type`标识迭代器距离的有符号类型。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 声明

所属类型：[`asc::std::insert_iterator`](insert_iterator.md)。

```cpp
// insert_iterator 类内声明节选；类模板参数和其余成员由所属类提供。
#if __cplusplus >= 202002L
using difference_type = ptrdiff_t;
#else
using difference_type = void;
#endif
```

## 约束说明

- 目标容器须支持对应的`insert(position, value)`操作；插入迭代器保存容器地址，不拥有容器。
- 容器须在适配器使用期间有效；插入操作还须遵守目标容器自身的迭代器失效规则。

## 调用示例

### SIMD 编程：收集有效分块

C++17 的 difference_type 为 void，C++20 为 ptrdiff_t。调用方 Packet 的 insert 是设备可调用成员。筛选值至少为 4 的分块，最多写四项，按结果位置加权求和。适配器保留筛选顺序。矢量核控制端累加各分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [31]。

启动一个矢量核，输入的 GM 首地址按 32 字节对齐。MTE2 每次搬运两条记录（8 个 int）到 UB，等待搬运结束后处理各记录。若最后只剩一条，直接读取它的四个元素。输出缓冲区至少有一个 int。

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace insert_iterator_difference_type_tile_simd_detail {
struct Packet {
    using value_type = int;
    using iterator = int*;
    int values[4]{};
    int used = 0;
    __aicore__ int* begin() { return values; }
    __aicore__ int* end() { return values + used; }
    __aicore__ iterator insert(iterator pos, int value)
    {
        const auto index = pos - values;
        for (int i = used; i > index; --i) { values[i] = values[i - 1]; }
        values[index] = value;
        ++used;
        return values + index;
    }
};

__aicore__ int tile_score(int (&row)[4])
{
    using Writer = asc::std::insert_iterator<Packet>;
#if __cplusplus >= 202002L
    static_assert(asc::std::is_same_v<Writer::difference_type, asc::std::ptrdiff_t>);
#else
    static_assert(asc::std::is_same_v<Writer::difference_type, void>);
#endif
    Packet packet{};
    Writer out(packet, packet.begin());
    for (unsigned i = 0; i < 4; ++i) {
        if (row[i] >= 4) {
            *out++ = row[i];
        }
    }
    int checksum = 0;
    for (int i = 0; i < packet.used; ++i) {
        checksum += (i + 1) * packet.values[i];
    }
    return checksum;
}
}

__global__ __vector__ void insert_iterator_difference_type_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    __ubuf__ int staged[8];
    int sum = 0;
    const unsigned paired = tiles - tiles % 2;
    for (unsigned tile = 0; tile < paired; tile += 2) {
        asc_copy_gm2ub(staged, input + 4ULL * tile, sizeof(staged));
        asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
        asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);
        for (unsigned half = 0; half < 2; ++half) {
            int row[4];
            for (unsigned j = 0; j < 4; ++j) { row[j] = staged[4 * half + j]; }
            sum += insert_iterator_difference_type_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += insert_iterator_difference_type_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT 编程：收集有效分块

C++17 的 difference_type 为 void，C++20 为 ptrdiff_t。调用方 Packet 的 insert 是设备可调用成员。筛选值至少为 4 的分块，最多写四项，按结果位置加权求和。适配器保留筛选顺序。每个线程写出自己分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [16,15]。

网格覆盖 tiles 个分块，每个线程使用私有的四元素数组。 迭代器及其所引用的对象只在这次分块处理期间使用。

```cpp
#include <asc/std/iterator>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace insert_iterator_difference_type_tile_simt_detail {
struct Packet {
    using value_type = int;
    using iterator = int*;
    int values[4]{};
    int used = 0;
    CANN_ASC_STL_SIMT_API int* begin() { return values; }
    CANN_ASC_STL_SIMT_API int* end() { return values + used; }
    CANN_ASC_STL_SIMT_API iterator insert(iterator pos, int value)
    {
        const auto index = pos - values;
        for (int i = used; i > index; --i) { values[i] = values[i - 1]; }
        values[index] = value;
        ++used;
        return values + index;
    }
};

CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Writer = asc::std::insert_iterator<Packet>;
#if __cplusplus >= 202002L
    static_assert(asc::std::is_same_v<Writer::difference_type, asc::std::ptrdiff_t>);
#else
    static_assert(asc::std::is_same_v<Writer::difference_type, void>);
#endif
    Packet packet{};
    Writer out(packet, packet.begin());
    for (unsigned i = 0; i < 4; ++i) {
        if (row[i] >= 4) {
            *out++ = row[i];
        }
    }
    int checksum = 0;
    for (int i = 0; i < packet.used; ++i) {
        checksum += (i + 1) * packet.values[i];
    }
    return checksum;
}
}

__global__ void insert_iterator_difference_type_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = insert_iterator_difference_type_tile_simt_detail::tile_score(row);
    }
}
```

## 关联API

- [`asc::std::insert_iterator`](insert_iterator.md)
- [本头文件的接口列表](asc_std_iterator.md)
