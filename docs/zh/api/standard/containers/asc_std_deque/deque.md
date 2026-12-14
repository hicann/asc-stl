# asc::std::deque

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

头文件路径为：`<asc/std/deque>`。

`asc::std::deque`按双端顺序访问和修改元素。

标准语义参考：[cppreference `deque`](https://en.cppreference.com/w/cpp/header/deque)。

## 声明

```cpp
namespace asc::std {
template<class T, class Allocator> class deque;
} // namespace asc::std
```

## 约束说明

- deque<T,A>显式allocator构造。
- 当前实现最多可同时保存 16 个元素。从任一端移除元素后，后续在任一端的插入都可复用空出的槽位。队列已满时再次插入，Host 抛出 `std::length_error`，设备端调用 `asc::std::terminate()`。
- empty/size/front/back/`operator[]`/随机访问迭代核心。
- 新端块分配时已有元素引用稳定。
- clear/析构。
- 仅容量充足和不抛出异常域。

## 调用示例

### SIMT

每线程根据 4 个有符号分块编号安排一行工作。0 为空位，负编号取绝对值并优先插在队首，正编号排在队尾。调用者提供至少 count × sizeof(RowArena) 字节、按 RowArena 对齐的 GM 工作区。把访问次序编码为十进制数字，示例编号均为 1 到 9。 输入 [-3,5,0,2]、[0,0,0,0]、[1,-4,-2,0] 得到 [352, 0, 241]。

```cpp
#include <asc/std/deque>
#include <asc/std/cstddef>

struct RowArena {
    alignas(16) unsigned char bytes[512];
    asc::std::size_t next;
    unsigned live;
};

template <class T>
struct RowAllocator {
    using value_type = T;
    using pointer = T*;
    using size_type = asc::std::size_t;
    template <class U>
    struct rebind { using other = RowAllocator<U>; };

    RowArena* row;
    CANN_ASC_STL_API explicit RowAllocator(RowArena* r) : row(r) {}
    template <class U>
    CANN_ASC_STL_API RowAllocator(const RowAllocator<U>& other) : row(other.row) {}
    CANN_ASC_STL_API T* allocate(size_type n) noexcept
    {
        static_assert(alignof(T) <= alignof(RowArena));
        const auto start = (row->next + alignof(T) - 1) & ~(alignof(T) - 1);
        if (start > sizeof(row->bytes) || n > (sizeof(row->bytes) - start) / sizeof(T)) {
            return nullptr;
        }
        row->next = start + n * sizeof(T);
        ++row->live;
        return reinterpret_cast<T*>(row->bytes + start);
    }
    CANN_ASC_STL_API void deallocate(T*, size_type) noexcept { --row->live; }
};
using Queue = asc::std::deque<int, RowAllocator<int>>;

__global__ void tiles_class(const int* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* arena = ::new (workspace + row * sizeof(RowArena)) RowArena{};
    Queue tasks{RowAllocator<int>{arena}};
    for (unsigned col = 0; col < 4; ++col) {
        const int tile = input[4 * row + col];
        if (tile < 0) {
            tasks.push_front(-tile);
        } else if (tile > 0) {
            tasks.push_back(tile);
        }
    }
    int digest = 0;
    for (auto it = tasks.begin(); it != tasks.end(); ++it) {
        digest = digest * 10 + *it;
    }
    output[row] = digest;
}
```

### SIMD

每核使用独立局部工作区，将负分块编号作为紧急任务插入队首、正编号追加到队尾。向量函数将首个任务编号写给本行 8 个消费分片。输出按 32 字节对齐。输入 [-3,5,0,2]、全 0 行、[1,-4,-2,0] 分别生成 8 个 3、0、2。

```cpp
#include <asc/std/deque>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

struct RowArena {
    alignas(16) unsigned char bytes[512];
    asc::std::size_t next;
    unsigned live;
};

template <class T>
struct RowAllocator {
    using value_type = T;
    using pointer = T*;
    using size_type = asc::std::size_t;
    template <class U>
    struct rebind { using other = RowAllocator<U>; };

    RowArena* row;
    CANN_ASC_STL_API explicit RowAllocator(RowArena* r) : row(r) {}
    template <class U>
    CANN_ASC_STL_API RowAllocator(const RowAllocator<U>& other) : row(other.row) {}
    CANN_ASC_STL_API T* allocate(size_type n) noexcept
    {
        static_assert(alignof(T) <= alignof(RowArena));
        const auto start = (row->next + alignof(T) - 1) & ~(alignof(T) - 1);
        if (start > sizeof(row->bytes) || n > (sizeof(row->bytes) - start) / sizeof(T)) {
            return nullptr;
        }
        row->next = start + n * sizeof(T);
        ++row->live;
        return reinterpret_cast<T*>(row->bytes + start);
    }
    CANN_ASC_STL_API void deallocate(T*, size_type) noexcept { --row->live; }
};
using Queue = asc::std::deque<int, RowAllocator<int>>;

__simd_vf__ inline void publish_tile(__ubuf__ int* dst, int id)
{
    unsigned lanes = 8;
    vector_bool mask = asc_update_mask_b32(lanes);
    vector_int32_t ids;
    asc_duplicate_scalar(ids, id, mask);
    asc_storealign(dst, ids, mask);
}

__global__ __vector__ void publish_next_tile(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    RowArena arena{};
    Queue tasks{RowAllocator<int>{&arena}};
    for (unsigned col = 0; col < 4; ++col) {
        const int tile = input[4 * row + col];
        if (tile < 0) {
            tasks.push_front(-tile);
        } else if (tile > 0) {
            tasks.push_back(tile);
        }
    }
    __ubuf__ int ids[8];
    publish_tile(ids, tasks.empty() ? 0 : tasks.front());
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, ids, sizeof(ids));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_deque.md)
