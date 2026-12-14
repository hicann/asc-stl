# asc::std::scoped_allocator_adaptor::size_type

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

头文件路径为：`<asc/std/scoped_allocator>`。

`asc::std::scoped_allocator_adaptor::size_type`标识容器大小的无符号类型。

标准语义参考：[cppreference `scoped_allocator`](https://en.cppreference.com/w/cpp/header/scoped_allocator)。

## 声明

所属类型：[`scoped_allocator_adaptor`](scoped_allocator_adaptor.md)。该成员直接取自外层分配器；OuterAllocator必须提供同名类型，不通过allocator_traits补缺。

```cpp
using size_type = typename OuterAllocator::size_type;
```

## 约束说明

- 此别名表示所属类型用于元素数量或大小的无符号整数类型；读取类型本身不分配内存，也不访问元素。
- 构造、分配和访问的运行条件见所属类型[asc::std::scoped_allocator_adaptor](scoped_allocator_adaptor.md)。

## 调用示例

### SIMD 编程：以元素个数申请分块

size_type 表示元素个数；一份分配可容纳两个分块值。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/scoped_allocator>
#include "c_api/asc_simd.h"
#include <asc/std/cstddef>

namespace scoped_allocator_adaptor_size_type_tile_simd_detail {
template<class T>
struct Pool {
    using value_type = T;
    using pointer = T*;
    using size_type = unsigned;
    using difference_type = asc::std::ptrdiff_t;
    template<class U> struct rebind { using other = Pool<U>; };

    T* slots = nullptr;
    unsigned* reserved = nullptr;
    __aicore__ unsigned max_size() const noexcept { return slots ? 2 : 0; }
    __aicore__ T* allocate(unsigned n)
    {
        if (!reserved || *reserved || n == 0 || n > max_size()) { return nullptr; }
        *reserved = n;
        return slots;
    }
    __aicore__ void deallocate(T* p, unsigned n)
    {
        if (p == slots && *reserved == n) { *reserved = 0; }
    }
    __aicore__ bool operator==(const Pool& other) const { return slots == other.slots; }
};

__aicore__ int tile_count(int a, int b)
{
    int first[2]{}, second[2]{};
    unsigned first_busy = 0, second_busy = 0;
    Pool<int> outer{first, &first_busy}, inner{second, &second_busy};
    using Scope = asc::std::scoped_allocator_adaptor<Pool<int>, Pool<int>>;
    Scope scope(outer, inner);
    Scope::size_type elements = 2;
    auto* p = scope.allocate(elements);
    scope.construct(p, a);
    scope.construct(p + 1, b);
    const int result = p[0] + p[1];
    scope.destroy(p + 1);
    scope.destroy(p);
    scope.deallocate(p, elements);
    return result;
}
}

__global__ __vector__ void scoped_allocator_adaptor_size_type_tile_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = scoped_allocator_adaptor_size_type_tile_simd_detail::tile_count(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT 编程：以元素个数申请分块

size_type 表示元素个数；一份分配可容纳两个分块值。线程分别计算两个分块的元素数。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程有独立暂存区。 输入是每块的两项非负长度。Pool 包装调用方已有的两个元素槽，一次只允许一份未归还的申请。

```cpp
#include <asc/std/scoped_allocator>
#include <asc/std/cstddef>
#include "simt_api/asc_simt.h"

namespace scoped_allocator_adaptor_size_type_tile_simt_detail {
template<class T>
struct Pool {
    using value_type = T;
    using pointer = T*;
    using size_type = unsigned;
    using difference_type = asc::std::ptrdiff_t;
    template<class U> struct rebind { using other = Pool<U>; };

    T* slots = nullptr;
    unsigned* reserved = nullptr;
    CANN_ASC_STL_SIMT_API unsigned max_size() const noexcept { return slots ? 2 : 0; }
    CANN_ASC_STL_SIMT_API T* allocate(unsigned n)
    {
        if (!reserved || *reserved || n == 0 || n > max_size()) { return nullptr; }
        *reserved = n;
        return slots;
    }
    CANN_ASC_STL_SIMT_API void deallocate(T* p, unsigned n)
    {
        if (p == slots && *reserved == n) { *reserved = 0; }
    }
    CANN_ASC_STL_SIMT_API bool operator==(const Pool& other) const { return slots == other.slots; }
};

CANN_ASC_STL_SIMT_API int tile_count(int a, int b)
{
    int first[2]{}, second[2]{};
    unsigned first_busy = 0, second_busy = 0;
    Pool<int> outer{first, &first_busy}, inner{second, &second_busy};
    using Scope = asc::std::scoped_allocator_adaptor<Pool<int>, Pool<int>>;
    Scope scope(outer, inner);
    Scope::size_type elements = 2;
    auto* p = scope.allocate(elements);
    scope.construct(p, a);
    scope.construct(p + 1, b);
    const int result = p[0] + p[1];
    scope.destroy(p + 1);
    scope.destroy(p);
    scope.deallocate(p, elements);
    return result;
}
}

__global__ void scoped_allocator_adaptor_size_type_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = scoped_allocator_adaptor_size_type_tile_simt_detail::tile_count(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [`asc::std::scoped_allocator_adaptor`](scoped_allocator_adaptor.md)
- [本头文件的接口列表](asc_std_scoped_allocator.md)
