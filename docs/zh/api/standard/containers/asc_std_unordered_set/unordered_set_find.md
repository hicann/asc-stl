# asc::std::unordered_set::find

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

`asc::std::unordered_set::find`返回与键或目标值匹配的元素位置。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `unordered_set`](https://en.cppreference.com/w/cpp/header/unordered_set)。

## 函数原型

所属类型：[`asc::std::unordered_set`](unordered_set.md)。

```cpp
// asc::std::unordered_set 类内的声明节选；模板形参和其他成员由所属类提供。
iterator find(const Key& key) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `key` | 输入 | 提供“查询与键或目标值匹配的元素位置”使用的对象引用；被引用对象须在调用期间有效。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `iterator` | 返回与键或目标值匹配的元素位置。 |

## 约束说明

- Host及AI Core SIMT编程下unordered_set<Key,Hash,Equal,A>显式GM arena。
- empty/size/bucket_count/begin/end/insert/find/count/clear。
- allocator回绑桶数组并在默认负载阈值上自动rehash。
- 碰撞链、重复键拒绝、rehash节点地址稳定、移动后旧迭代器有效与析构。
- 仅容量充足和不抛出异常域。
- Host和AI Core SIMT编程。
- 本操作使用容器选定的`Hash`及`Equal`定位键；等价键必须产生相同哈希，且键相关状态须保持有效。自定义键、忽略字段和对象字节回退的要求见[unordered_set约束](unordered_set.md)。

## 调用示例

每个 SIMT 线程处理 4 个分组标签，0 为空位，负标签取绝对值。输入标签须排除 `INT_MIN`，以免取负时发生有符号整数溢出。Host 分配至少 count × sizeof(RowStorage) 字节、按 RowStorage 对齐的 GM 工作区，节点和桶仅在本行的 512 字节区间内分配。查找标签 2；命中时返回该标签，未命中返回 0。 每行最后附加一个待查询标签，示例中为 2。 三行 [-2,2,5,0]、全 0 行、[4,-1,4,1] 的结果为 [2, 0, 0]。

```cpp
#include <asc/std/unordered_set>
#include <asc/std/cstddef>
#include <asc/memory>
#include <asc/std/functional>

using Alloc = asc::arena_allocator<unsigned char>;
using Table = asc::std::unordered_set<int, asc::std::hash<int>, asc::std::equal_to<int>, Alloc>;
struct RowStorage {
    alignas(16) unsigned char bytes[512];
    asc::monotonic_arena arena;
    alignas(Table) unsigned char table[sizeof(Table)];
};

__global__ void group_unordered_set_find(const int* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* storage = ::new (workspace + row * sizeof(RowStorage)) RowStorage{};
    storage->arena = asc::monotonic_arena(storage->bytes, sizeof(storage->bytes));
    Alloc alloc{storage->arena};
    auto& bins = *::new (storage->table) Table{alloc};
    for (unsigned c = 0; c < 4; ++c) {
        const int label = input[5 * row + c];
        if (label != 0) {
            const int id = label < 0 ? -label : label;
            bins.insert(id);
        }
    }
    auto hit = bins.find(input[5 * row + 4]);
    output[row] = hit == bins.end() ? 0 : *hit;
    bins.~Table();
}
```

## 关联API

- [`asc::std::unordered_set`](unordered_set.md)
- [本头文件的接口列表](asc_std_unordered_set.md)
