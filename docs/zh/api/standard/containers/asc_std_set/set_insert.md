# asc::std::set::insert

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

`asc::std::set::insert`在指定位置插入元素并按容器规则更新迭代器。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `set`](https://en.cppreference.com/w/cpp/header/set)。

## 函数原型

所属类型：[`asc::std::set`](set.md)。

### 原型1

```cpp
// asc::std::set 类内的声明节选；模板形参和其他成员由所属类提供。
pair<iterator, bool> insert(Key&& key);
```

### 原型2

```cpp
// asc::std::set 类内的声明节选；模板形参和其他成员由所属类提供。
pair<iterator, bool> insert(const Key& key);
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `key` | 输入/输出 | 提供“在指定位置插入元素并按容器规则更新迭代器”使用的对象引用；被引用对象须在调用期间有效。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `key` | 输入 | 提供“在指定位置插入元素并按容器规则更新迭代器”使用的对象引用；被引用对象须在调用期间有效。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `pair<iterator, bool>` | 返回插入位置及是否新增元素的信息；具体结果形式由所选原型确定。 |
| 原型2 | `pair<iterator, bool>` | 返回插入位置及是否新增元素的信息；具体结果形式由所选原型确定。 |

## 约束说明

- 新增时返回 `{新元素迭代器, true}`，重复键返回 `{已有元素迭代器, false}`。节点分配返回空指针时调用 `asc::std::terminate()`，不受断言开关控制。
- Host及AI Core SIMT编程下set<Key,Compare,A>显式GM arena。
- allocator以及Compare+allocator构造。
- empty/size/begin/end/insert/find/count/clear。
- AVL平衡与对数级插入/查找核心。
- 重复键拒绝、有序迭代、移动和析构。
- 仅容量充足和不抛出异常键/比较/allocator域。
- Host和AI Core SIMT编程。

## 调用示例

每个 SIMT 线程处理 4 个分组标签，0 为空位，负标签取绝对值。Host 分配至少 count × sizeof(RowStorage) 字节、按 RowStorage 对齐的 GM 工作区，节点仅在本行的 512 字节区间内分配。正标签直接插入，负标签用其绝对值构造插入值。通过插入结果统计重复次数。 三行 [-2,2,5,0]、全 0 行、[4,-1,4,1] 的结果为 [1, 0, 2]。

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

__global__ void group_set_insert(const int* input, int* output, unsigned char* workspace, unsigned count)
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

- [`asc::std::set`](set.md)
- [本头文件的接口列表](asc_std_set.md)
