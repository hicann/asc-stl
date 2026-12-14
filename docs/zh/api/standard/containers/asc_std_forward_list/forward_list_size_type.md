# asc::std::forward_list::size_type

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

头文件路径为：`<asc/std/forward_list>`。

`asc::std::forward_list::size_type`标识容器大小的无符号类型。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `forward_list`](https://en.cppreference.com/w/cpp/header/forward_list)。

## 声明

所属类型：[`asc::std::forward_list`](forward_list.md)。

```cpp
// asc::std::forward_list 类内的声明节选；模板形参和其他成员由所属类提供。
using size_type = unsigned long;
```

## 约束说明

- 此别名表示所属类型用于元素数量或大小的无符号整数类型；读取类型本身不分配内存，也不访问元素。
- 构造、分配和访问的运行条件见所属类型[asc::std::forward_list](forward_list.md)。

## 调用示例

每线程从 4 个分块编号构造一行反向访问记录，0 表示空位，编号以绝对值存储，新编号插在表头。调用者提供至少 count × sizeof(RowArena) 字节、按 RowArena 对齐的 GM 工作区。报告本行待执行分块数。 输入 [-3,5,0,2]、[0,0,0,0]、[1,-4,-2,0] 得到 [3, 0, 3]。

```cpp
#include <asc/std/forward_list>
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
using Queue = asc::std::forward_list<int, RowAllocator<int>>;

__global__ void tiles_size_type(const int* input, int* output, unsigned char* workspace, unsigned count)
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
            tasks.push_front(tile);
        }
    }
    Queue::size_type pending = 0;
    for (auto it = tasks.begin(); it != tasks.end(); ++it) {
        ++pending;
    }
    output[row] = static_cast<int>(pending);
}
```

## 关联API

- [`asc::std::forward_list`](forward_list.md)
- [本头文件的接口列表](asc_std_forward_list.md)
