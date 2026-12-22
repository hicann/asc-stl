# asc::std::unordered_set::iterator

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

头文件路径为：`<asc/std/unordered_set>`。

`asc::std::unordered_set::iterator` 可递增以遍历集合。`begin()`、`find()` 和 `insert()` 返回的迭代器都以只读方式访问键。`*it` 返回 `const Key&`，`it.operator->()` 返回 `const Key*`。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `unordered_set`](https://en.cppreference.com/w/cpp/header/unordered_set)。

## 声明

所属类型：[`asc::std::unordered_set`](unordered_set.md)。

```cpp
// asc::std::unordered_set 类内的声明节选；模板形参和其他成员由所属类提供。
using iterator = typename table_type::iterator;
```

## 约束说明

- `end()` 可用于比较。解引用、箭头访问和自增要求迭代器指向现存节点。开启库断言时，这些操作会诊断空节点。
- Host及AI Core SIMT编程下unordered_set<Key,Hash,Equal,A>显式GM arena。
- empty/size/bucket_count/begin/end/insert/find/count/clear。
- allocator回绑桶数组并在默认负载阈值上自动rehash。
- 碰撞链、重复键拒绝、rehash节点地址稳定、移动后旧迭代器有效与析构。
- 仅容量充足和不抛出异常域。
- Host和AI Core SIMT编程。

## 调用示例

每个 SIMT 线程处理 4 个分组标签，0 为空位，负标签取绝对值。输入标签须排除 `INT_MIN`，以免取负时发生有符号整数溢出。Host 分配至少 count × sizeof(RowStorage) 字节、按 RowStorage 对齐的 GM 工作区，节点和桶仅在本行的 512 字节区间内分配。遍历哈希表，用与迭代次序无关的求和得到所有不同标签之和。 三行 [-2,2,5,0]、全 0 行、[4,-1,4,1] 的结果为 [7, 0, 5]。

```cpp
#include <asc/std/unordered_set>
#include <asc/std/cstddef>
#include <asc/memory>
#include <asc/std/functional>

struct RowStorage {
    alignas(16) unsigned char bytes[512];
    asc::monotonic_arena arena;
};
using Alloc = asc::arena_allocator<unsigned char>;
using Table = asc::std::unordered_set<int, asc::std::hash<int>, asc::std::equal_to<int>, Alloc>;

__global__ void group_unordered_set_iterator(const int* input, int* output, unsigned char* workspace, unsigned count)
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
    int result = 0;
    for (Table::iterator it = bins.begin(); it != bins.end(); ++it) {
        result += *it;
    }
    output[row] = result;
}
```

## 关联API

- [`asc::std::unordered_set`](unordered_set.md)
- [本头文件的接口列表](asc_std_unordered_set.md)
