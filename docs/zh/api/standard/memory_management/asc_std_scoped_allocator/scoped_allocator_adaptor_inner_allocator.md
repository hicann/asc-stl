# asc::std::scoped_allocator_adaptor::inner_allocator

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

`asc::std::scoped_allocator_adaptor::inner_allocator`返回保存的内层适配器；无内层分配器时返回适配器自身。

标准语义参考：[cppreference `scoped_allocator`](https://en.cppreference.com/w/cpp/header/scoped_allocator)。

## 函数原型

所属类型：[`asc::std::scoped_allocator_adaptor`](scoped_allocator_adaptor.md)。

### 原型1

```cpp
// asc::std::scoped_allocator_adaptor 类内的声明节选；模板形参和其他成员由所属类提供。
const inner_allocator_type& inner_allocator() const noexcept;
```

### 原型2

```cpp
// asc::std::scoped_allocator_adaptor 类内的声明节选；模板形参和其他成员由所属类提供。
inner_allocator_type& inner_allocator() noexcept;
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

无参数。

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `const inner_allocator_type &` | 返回保存的内层适配器；无内层分配器时返回适配器自身。 |
| 原型2 | `inner_allocator_type &` | 返回保存的内层适配器；无内层分配器时返回适配器自身。 |

## 约束说明

- 没有内层分配器时返回适配器自身；有内层分配器时返回保存的内层适配器。
- 返回引用不转移所有权；所属适配器须覆盖该引用的使用期。

## 调用示例

### SIMD 编程：归并内层分块结果

通过可变引用申请内层槽位，并用常量引用核对当前内层资源。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/scoped_allocator>
#include "c_api/asc_simd.h"
#include <asc/std/cstddef>

namespace scoped_allocator_adaptor_inner_allocator_tile_simd_detail {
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
    auto& arena = scope.inner_allocator();
    const Scope& view = scope;
    auto* p = arena.allocate(1);
    arena.construct(p, a + b);
    const int result = view.inner_allocator().outer_allocator() == inner ? *p : -1;
    arena.destroy(p);
    arena.deallocate(p, 1);
    return result;
}
}

__global__ __vector__ void scoped_allocator_adaptor_inner_allocator_tile_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = scoped_allocator_adaptor_inner_allocator_tile_simd_detail::tile_count(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT 编程：归并内层分块结果

通过可变引用申请内层槽位，并用常量引用核对当前内层资源。线程分别计算两个分块的元素数。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程有独立暂存区。 输入是每块的两项非负长度。Pool 包装调用方已有的两个元素槽，一次只允许一份未归还的申请。

```cpp
#include <asc/std/scoped_allocator>
#include <asc/std/cstddef>
#include "simt_api/asc_simt.h"

namespace scoped_allocator_adaptor_inner_allocator_tile_simt_detail {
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
    auto& arena = scope.inner_allocator();
    const Scope& view = scope;
    auto* p = arena.allocate(1);
    arena.construct(p, a + b);
    const int result = view.inner_allocator().outer_allocator() == inner ? *p : -1;
    arena.destroy(p);
    arena.deallocate(p, 1);
    return result;
}
}

__global__ void scoped_allocator_adaptor_inner_allocator_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = scoped_allocator_adaptor_inner_allocator_tile_simt_detail::tile_count(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [`asc::std::scoped_allocator_adaptor`](scoped_allocator_adaptor.md)
- [本头文件的接口列表](asc_std_scoped_allocator.md)
