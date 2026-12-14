# asc::std::set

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

头文件路径为：`<asc/std/set>`。

`asc::std::set`按比较顺序保存唯一键。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `set`](https://en.cppreference.com/w/cpp/header/set)。

## 声明

```cpp
namespace asc::std {
template<class Key, class Compare, class Allocator> class set;
} // namespace asc::std
```

## 约束说明

- Host及AI Core SIMT编程下set<Key,Compare,A>显式GM arena。
- allocator以及Compare+allocator构造。
- empty/size/begin/end/insert/find/count/clear。
- AVL平衡与对数级插入/查找核心。
- 重复键拒绝、有序迭代、移动和析构。
- 仅容量充足和不抛出异常键/比较/allocator域。
- Host和AI Core SIMT编程。

## 调用示例

每个 SIMT 线程处理 4 个分组标签，0 为空位，负标签取绝对值。Host 分配至少 count × sizeof(RowStorage) 字节、按 RowStorage 对齐的 GM 工作区，节点仅在本行的 512 字节区间内分配。输出本行不同标签的数量。 三行 [-2,2,5,0]、全 0 行、[4,-1,4,1] 的结果为 [2, 0, 2]。

```cpp
#include <asc/std/set>
#include <asc/std/cstddef>
#include <asc/memory>
#include <asc/std/functional>

struct RowStorage {
    alignas(16) unsigned char bytes[512];
    asc::monotonic_arena arena;
};
using Alloc = asc::arena_allocator<unsigned char>;
using Table = asc::std::set<int, asc::std::less<int>, Alloc>;

__global__ void group_set(const int* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* storage = ::new (workspace + row * sizeof(RowStorage)) RowStorage{};
    storage->arena = asc::monotonic_arena(storage->bytes, sizeof(storage->bytes));
    Alloc alloc{storage->arena};
    Table bins{alloc};
    for (unsigned c = 0; c < 4; ++c) {
        const int label = input[4 * row + c];
        if (label != 0) {
            const int id = label < 0 ? -label : label;
            bins.insert(id);
        }
    }
    const auto count_bins = bins.size();
    output[row] = static_cast<int>(count_bins);
}
```

## 关联API

- [本头文件的接口列表](asc_std_set.md)
