# asc::std::unordered_set::insert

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

`asc::std::unordered_set::insert`仅当容器中没有等价键时才插入元素。若键已存在，返回指向原元素的迭代器和 `false`，原元素保持不变。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `unordered_set`](https://en.cppreference.com/w/cpp/header/unordered_set)。

## 函数原型

所属类型：[`unordered_set`](unordered_set.md)。返回类型以auto作签名摘要：实际结果对象具有iterator类型的first与bool类型的second，不是asc::std::pair。

### 原型1

```cpp
auto insert(const Key& key);
```

### 原型2

```cpp
auto insert(Key&& key);
```

## 参数说明

### 原型1的参数

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `key` | 输入 | 待插入键；键不存在时复制构造新元素，已存在时不插入。 |

### 原型2的参数

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `key` | 输入 | 待插入键；键不存在时移动构造新元素，源对象可能被移动；已存在时不消耗来源。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `含first/second的结果对象` | 先检查 `first != end()`，再用 `second` 区分新增和重复键。 |
| 原型2 | `含first/second的结果对象` | 先检查 `first != end()`，再用 `second` 区分新增和重复键。 |

## 约束说明

- 新增时返回 `{新元素迭代器, true}`，重复键返回 `{已有元素迭代器, false}`。桶或节点分配返回空指针时返回 `{end(), false}`。
- Host及AI Core SIMT编程下unordered_set<Key,Hash,Equal,A>显式GM arena。
- empty/size/bucket_count/begin/end/insert/find/count/clear。
- allocator回绑桶数组并在默认负载阈值上自动rehash。
- 碰撞链、重复键拒绝、rehash节点地址稳定、移动后旧迭代器有效与析构。
- 键操作、哈希、相等比较和分配器操作须不抛出异常。
- Host和AI Core SIMT编程。
- 本操作使用容器选定的`Hash`及`Equal`定位键；等价键必须产生相同哈希，且键相关状态须保持有效。自定义键、忽略字段和对象字节回退的要求见[unordered_set约束](unordered_set.md)。

## 调用示例

每个 SIMT 线程处理 4 个分组标签，0 为空位，负标签取绝对值。输入标签须排除 `INT_MIN`，以免取负时发生有符号整数溢出。Host 分配至少 count × sizeof(RowStorage) 字节、按 RowStorage 对齐的 GM 工作区，节点和桶仅在本行的 512 字节区间内分配。正标签直接插入，负标签用其绝对值构造插入值。通过插入结果统计重复次数。 三行 [-2,2,5,0]、全 0 行、[4,-1,4,1] 的结果为 [1, 0, 2]。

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

__global__ void group_unordered_set_insert(const int* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* storage = ::new (workspace + row * sizeof(RowStorage)) RowStorage{};
    storage->arena = asc::monotonic_arena(storage->bytes, sizeof(storage->bytes));
    Alloc alloc{storage->arena};
    Table bins{alloc};
    int duplicates = 0;
    for (unsigned c = 0; c < 4; ++c) {
        const int label = input[4 * row + c];
        if (label != 0) {
            auto hit = label > 0 ? bins.insert(label) : bins.insert(-label);
            if (!hit.second) {
                ++duplicates;
            }
        }
    }
    output[row] = duplicates;
}
```

## 关联API

- [`asc::std::unordered_set`](unordered_set.md)
- [本头文件的接口列表](asc_std_unordered_set.md)
