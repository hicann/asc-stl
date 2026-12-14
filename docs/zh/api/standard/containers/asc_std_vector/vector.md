# asc::std::vector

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

头文件路径为：`<asc/std/vector>`。

`asc::std::vector`在连续存储中保存可增长的元素序列。

标准语义参考：[cppreference `vector`](https://en.cppreference.com/w/cpp/header/vector)。

## 声明

```cpp
namespace asc::std {
template<class T, class Allocator> class vector;
} // namespace asc::std
```

## 约束说明

- 构造时显式提供`Allocator`对象；分配器须能为`T`提供和释放连续存储。
- `operator[]`的下标须小于`size()`；调用`front()`、`back()`或`pop_back()`前须非空。
- 插入可能导致扩容；分配器和元素类型须支持相应分配、构造及移动操作。扩容会使指向原存储的指针、引用和迭代器失效。
- 在Device侧使用时，所调用的分配器及元素操作须在相应编程模式可用，且不得抛出异常；使用前须保证分配能够成功，或已预留足够容量。
- 当前移动赋值释放目标原存储、复制源分配器并接管源存储，使源容器变为空；它不按分配器传播特征选择逐元素移动路径。

## 调用示例

### SIMT

每线程读取一行 4 个通道宽度，0 表示通道未启用。Host 提供至少 count × sizeof(RowStorage) 字节、按 RowStorage 对齐的独立工作区，每行最多存 4 个宽度。收集启用通道的宽度并求和，得到打包后的行宽。 三行输入 [0,4,0,3]、[1,0,2,0]、[0,0,0,0] 的输出为 [7, 3, 0]。

```cpp
#include <asc/std/vector>
#include <asc/std/cstddef>

struct RowStorage {
    int slots[4];
    bool used;
};
struct RowAllocator {
    RowStorage* row;
    CANN_ASC_STL_API int* allocate(asc::std::size_t n) noexcept
    {
        if (row->used || n > 4) {
            return nullptr;
        }
        row->used = true;
        return row->slots;
    }
    CANN_ASC_STL_API void deallocate(int*, asc::std::size_t) noexcept
    {
        row->used = false;
    }
};
using Lengths = asc::std::vector<int, RowAllocator>;

__global__ void packed_widths(const int* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* storage = ::new (workspace + row * sizeof(RowStorage)) RowStorage{};
    Lengths lengths{RowAllocator{storage}};
    lengths.reserve(4);
    for (unsigned c = 0; c < 4; ++c) {
        const int width = input[4 * row + c];
        if (width > 0) {
            lengths.push_back(width);
        }
    }
    int packed = 0;
    for (int width : lengths) {
        packed += width;
    }
    output[row] = packed;
}
```

### SIMD

每核从 GM 行读取 4 个通道宽度，在局部四槽分配器上收集启用通道。向量函数将打包宽度广播给下游的 8 个分片描述符。输入 [0,4,0,3]、[1,0,2,0]、[0,0,0,0] 得到三块输出，各含 8 个 7、3、0。输出按 32 字节对齐。

```cpp
#include <asc/std/vector>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

struct RowStorage {
    int slots[4];
    bool used;
};
struct RowAllocator {
    RowStorage* row;
    CANN_ASC_STL_API int* allocate(asc::std::size_t n) noexcept
    {
        if (row->used || n > 4) {
            return nullptr;
        }
        row->used = true;
        return row->slots;
    }
    CANN_ASC_STL_API void deallocate(int*, asc::std::size_t) noexcept
    {
        row->used = false;
    }
};
using Lengths = asc::std::vector<int, RowAllocator>;

__simd_vf__ inline void fill_lengths(__ubuf__ int* dst, int width)
{
    unsigned valid = 8;
    vector_bool mask = asc_update_mask_b32(valid);
    vector_int32_t value;
    asc_duplicate_scalar(value, width, mask);
    asc_storealign(dst, value, mask);
}

__global__ __vector__ void broadcast_row_width(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    RowStorage storage{};
    Lengths lengths{RowAllocator{&storage}};
    lengths.reserve(4);
    for (unsigned c = 0; c < 4; ++c) {
        const int width = input[4 * row + c];
        if (width > 0) {
            lengths.push_back(width);
        }
    }
    int total = 0;
    for (int width : lengths) {
        total += width;
    }
    __ubuf__ int metadata[8];
    fill_lengths(metadata, total);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, metadata, sizeof(metadata));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_vector.md)
