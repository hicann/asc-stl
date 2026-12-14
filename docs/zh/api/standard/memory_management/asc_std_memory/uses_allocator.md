# asc::std::uses_allocator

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

头文件路径为：`<asc/std/memory>`、`<asc/std/tuple>`。

`asc::std::uses_allocator`在编译期判断类型是否接受指定分配器构造。

标准语义参考：[cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory)。

## 声明

### 原型1

```cpp
namespace asc::std {
template<class T, class Allocator> struct uses_allocator;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/memory>`、`<asc/std/tuple>`。

### 原型2

```cpp
namespace asc::std {
template<class... T, class Allocator> struct uses_allocator<asc::std::tuple<T...>, Allocator>;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/memory>`、`<asc/std/tuple>`。

## 约束说明

- 有`T::allocator_type`且来源分配器可转换为该类型时，普通主模板取`true`；否则取`false`。
- `tuple`的公开特化取`true`；这个类型特征不实际构造对象或保证某个构造函数可用。

## 调用示例

### SIMD 编程：以资源偏移构造分块位置

先检查记录是否声明兼容的 allocator_type，再调用资源感知构造函数；普通 int 的检查为 false。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace uses_allocator_record_simd_detail {
struct Resource { int offset; };
struct Count {
    using allocator_type = Resource;
    int value;
    __aicore__ Count(asc::std::allocator_arg_t, const Resource& resource, int local)
        : value(resource.offset + local) {}
};

__aicore__ int valid_length(int a, int b)
{
    static_assert(asc::std::uses_allocator<Count, Resource>::value);
    static_assert(!asc::std::uses_allocator_v<int, Resource>);
    const Resource region{a};
    Count tile(asc::std::allocator_arg, region, b);
    return tile.value;
}
}

__global__ __vector__ void uses_allocator_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = uses_allocator_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT 编程：以资源偏移构造分块位置

先检查记录是否声明兼容的 allocator_type，再调用资源感知构造函数；普通 int 的检查为 false。每个线程写出自身分块的有效长度。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程独立管理自身局部存储。 每块输入为相邻的两个非负长度，输出与输入分开存放。

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace uses_allocator_record_simt_detail {
struct Resource { int offset; };
struct Count {
    using allocator_type = Resource;
    int value;
    CANN_ASC_STL_SIMT_API Count(asc::std::allocator_arg_t, const Resource& resource, int local)
        : value(resource.offset + local) {}
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    static_assert(asc::std::uses_allocator<Count, Resource>::value);
    static_assert(!asc::std::uses_allocator_v<int, Resource>);
    const Resource region{a};
    Count tile(asc::std::allocator_arg, region, b);
    return tile.value;
}
}

__global__ void uses_allocator_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = uses_allocator_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_memory.md)
