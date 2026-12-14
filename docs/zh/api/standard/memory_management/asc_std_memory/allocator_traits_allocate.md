# asc::std::allocator_traits::allocate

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

`asc::std::allocator_traits::allocate`向调用方提供的分配器申请对象存储。

标准语义参考：[cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory)。

## 函数原型

所属类型：[`asc::std::allocator_traits`](allocator_traits.md)。

### 原型1

```cpp
// asc::std::allocator_traits 类内的声明节选；模板形参和其他成员由所属类提供。
static constexpr pointer allocate(allocator_type& allocator, size_type count);
```

### 原型2

```cpp
// asc::std::allocator_traits 类内的声明节选；模板形参和其他成员由所属类提供。
static constexpr pointer allocate(allocator_type& allocator, size_type count, const_void_pointer hint);
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `allocator` | 输入/输出 | 负责对象存储分配与释放的分配器。 |
| `count` | 输入 | 待申请存储可容纳的元素个数，按count个value_type对象申请。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `allocator` | 输入/输出 | 负责对象存储分配与释放的分配器。 |
| `count` | 输入 | 待申请存储可容纳的元素个数，按count个value_type对象申请。 |
| `hint` | 输入 | 局部性提示地址，通常取自同一分配器先前返回的指针；可为空，分配器可忽略。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `pointer` | 返回分配器取得的存储地址；须按对应分配器规则释放。 |
| 原型2 | `pointer` | 返回分配器取得的存储地址；须按对应分配器规则释放。 |

## 约束说明

- 向给定分配器申请`count`个`value_type`的未初始化存储，不构造元素。
- 提示形式在分配器接受`hint`时传递它，否则忽略提示并调用单参数`allocate`。
- 数量、执行位置、分配失败行为和后续释放规则由分配器约定。

## 调用示例

### SIMD 编程：管理分块暂存区

先用带 hint 的重载从没有 hint 成员的资源申请，释放后用无 hint 重载重新取得同一槽位。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace allocator_traits_allocate_record_simd_detail {
template<class T>
struct Pool {
    using value_type = T;
    T* slots;
    unsigned* reserved;
    __aicore__ T* allocate(asc::std::size_t n)
    {
        if (*reserved || n == 0 || n > 2) { return nullptr; }
        *reserved = static_cast<unsigned>(n);
        return slots;
    }
    __aicore__ void deallocate(T* p, asc::std::size_t n) noexcept
    {
        if (p == slots && *reserved == n) { *reserved = 0; }
    }
    __aicore__ asc::std::size_t max_size() const noexcept { return 2; }
};

__aicore__ int valid_length(int a, int b)
{
    int words[2]{};
    unsigned reserved = 0;
    Pool<int> pool{words, &reserved};
    using Traits = asc::std::allocator_traits<Pool<int>>;
    int* p = Traits::allocate(pool, 2, static_cast<const void*>(words));
    Traits::construct(pool, p, a);
    Traits::construct(pool, p + 1, b);
    const int result = p[0] + p[1];
    Traits::destroy(pool, p + 1);
    Traits::destroy(pool, p);
    Traits::deallocate(pool, p, 2);
    int* next = Traits::allocate(pool, 1);
    const bool reused = next == words;
    Traits::deallocate(pool, next, 1);
    return reused && reserved == 0 ? result : -1;
}
}

__global__ __vector__ void allocator_traits_allocate_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = allocator_traits_allocate_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT 编程：管理分块暂存区

先用带 hint 的重载从没有 hint 成员的资源申请，释放后用无 hint 重载重新取得同一槽位。每个线程写出自身分块的有效长度。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程独立管理自身局部存储。 每块输入为相邻的两个非负长度，输出与输入分开存放。

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace allocator_traits_allocate_record_simt_detail {
template<class T>
struct Pool {
    using value_type = T;
    T* slots;
    unsigned* reserved;
    CANN_ASC_STL_SIMT_API T* allocate(asc::std::size_t n)
    {
        if (*reserved || n == 0 || n > 2) { return nullptr; }
        *reserved = static_cast<unsigned>(n);
        return slots;
    }
    CANN_ASC_STL_SIMT_API void deallocate(T* p, asc::std::size_t n) noexcept
    {
        if (p == slots && *reserved == n) { *reserved = 0; }
    }
    CANN_ASC_STL_SIMT_API asc::std::size_t max_size() const noexcept { return 2; }
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    int words[2]{};
    unsigned reserved = 0;
    Pool<int> pool{words, &reserved};
    using Traits = asc::std::allocator_traits<Pool<int>>;
    int* p = Traits::allocate(pool, 2, static_cast<const void*>(words));
    Traits::construct(pool, p, a);
    Traits::construct(pool, p + 1, b);
    const int result = p[0] + p[1];
    Traits::destroy(pool, p + 1);
    Traits::destroy(pool, p);
    Traits::deallocate(pool, p, 2);
    int* next = Traits::allocate(pool, 1);
    const bool reused = next == words;
    Traits::deallocate(pool, next, 1);
    return reused && reserved == 0 ? result : -1;
}
}

__global__ void allocator_traits_allocate_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = allocator_traits_allocate_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [`asc::std::allocator_traits`](allocator_traits.md)
- [本头文件的接口列表](asc_std_memory.md)
