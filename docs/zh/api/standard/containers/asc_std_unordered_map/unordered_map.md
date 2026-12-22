# asc::std::unordered_map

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

头文件路径为：`<asc/std/unordered_map>`。

`asc::std::unordered_map`按哈希桶组织键值对。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `unordered_map`](https://en.cppreference.com/w/cpp/header/unordered_map)。

## 声明

```cpp
namespace asc::std {
template<class Key, class T, class Hash, class Equal, class Allocator> class unordered_map;
} // namespace asc::std
```

## 约束说明

- Host及AI Core SIMT编程下unordered_map<Key,T,Hash,Equal,A>显式GM arena。
- empty/size/bucket_count/begin/end/insert/find/count/`operator[]`/clear。
- 容器用重绑定的分配器分配桶数组，并在超过默认负载阈值时扩桶。多个键落入同一个桶时，查找可能需要多次调用 `Equal`。
- 碰撞链、重复键拒绝、rehash节点地址稳定、移动后旧迭代器有效与析构。
- 仅容量充足和不抛出异常域。
- Host和AI Core SIMT编程。
- `Hash`和`Equal`须可默认构造、复制，并能在调用位置处理相应键；本容器要求这些调用不抛出异常。`Equal`须构成键的等价关系，且`Equal(a, b)`成立时`Hash(a)`与`Hash(b)`必须相同。
- 只对参与相等判断的键值计算哈希；若键含填充、被相等判断忽略的缓存字段或非平凡状态，须显式提供合适的`Hash`。泛型对象字节回退的条件见[hash说明](../../utilities/asc_std_bitset/hash.md)。
- 键位于容器期间，不得修改所选`Hash`或`Equal`依赖的内容；哈希值相同的不同键由`Equal`进一步区分。

## 调用示例

每个 SIMT 线程处理 4 个分组标签，0 为空位，负标签取绝对值。输入标签须排除 `INT_MIN`，以免取负时发生有符号整数溢出。Host 分配至少 count × sizeof(RowStorage) 字节、按 RowStorage 对齐的 GM 工作区，节点和桶仅在本行的 512 字节区间内分配。输出出现次数最多的标签的计数。 三行 [-2,2,5,0]、全 0 行、[4,-1,4,1] 的结果为 [2, 0, 2]。

```cpp
#include <asc/std/unordered_map>
#include <asc/std/cstddef>
#include <asc/memory>
#include <asc/std/functional>

struct RowStorage {
    alignas(16) unsigned char bytes[512];
    asc::monotonic_arena arena;
};
using Alloc = asc::arena_allocator<unsigned char>;
using Table = asc::std::unordered_map<int, int, asc::std::hash<int>, asc::std::equal_to<int>, Alloc>;

__global__ void group_unordered_map(const int* input, int* output, unsigned char* workspace, unsigned count)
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
            ++bins[id];
        }
    }
    int largest = 0;
    for (auto it = bins.begin(); it != bins.end(); ++it) {
        if (it->second > largest) {
            largest = it->second;
        }
    }
    output[row] = largest;
}
```

## 关联API

- [本头文件的接口列表](asc_std_unordered_map.md)
