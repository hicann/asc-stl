# asc::std::basic_string::reserve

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

头文件路径为：`<asc/std/string>`。

`asc::std::basic_string::reserve`请求至少可容纳指定数量元素的存储容量。

标准语义参考：[cppreference `string`](https://en.cppreference.com/w/cpp/header/string)。

## 函数原型

所属类型：[`asc::std::basic_string`](basic_string.md)。

```cpp
// asc::std::basic_string 类内的声明节选；模板形参和其他成员由所属类提供。
void reserve(size_type requested);
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `requested` | 输入 | 请求的最低字符容量；requested + 1须能由size_type表示，并能由分配器分配。成功返回后capacity()不小于requested。 |

## 返回值说明

无返回值。

## 约束说明

- 纯SIMT使用还须遵循所属类型的[工具链验证边界](basic_string.md#simt工具链验证边界)。

- 分配器须提供至少requested + 1个字符的存储，额外1个位置用于终止空字符；分配返回空指针时调用terminate，不保证以异常返回。requested + 1无法表示时也调用terminate。

- basic_string<char,Traits,A>显式allocator构造。
- plain/local字符来源的append/push_back/clear。
- size/capacity/data/c_str/迭代/索引与析构。
- 仅容量充足和不抛出异常域。

## 调用示例

每线程读取一个 4 字节 ASCII 标签，遇到零就结束。每行的字符串对象、分配器状态及 64 字节存储都在 GM；调用者须提供按 RowStorage 对齐且至少 count × sizeof(RowStorage) 字节的工作区。预留将来追加路径组件的空间，再写入当前标签，报告当前长度。 输入 “ab”、填满字段的 “xyzz”、全零字段，得到 [2, 4, 0]。

```cpp
#include <asc/std/string>
#include <asc/std/cstddef>
#include <asc/memory>

using Alloc = asc::arena_allocator<char>;
using Label = asc::std::basic_string<char, asc::std::char_traits<char>, Alloc>;
struct RowStorage {
    alignas(16) unsigned char bytes[64];
    asc::monotonic_arena arena;
    alignas(Label) unsigned char object[sizeof(Label)];
};

__global__ void labels_basic_string_reserve(const char* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* storage = ::new (workspace + row * sizeof(RowStorage)) RowStorage{};
    storage->arena = asc::monotonic_arena(storage->bytes, sizeof(storage->bytes));
    auto& tag = *::new (storage->object) Label{Alloc{storage->arena}};
    tag.reserve(32);
    for (unsigned k = 0; k < 4; ++k) {
        const char c = input[4 * row + k];
        if (c == 0) {
            break;
        }
        tag.push_back(c);
    }
    output[row] = static_cast<int>(tag.size());
    tag.~Label();
}
```

## 关联API

- [`asc::std::basic_string`](basic_string.md)
- [本头文件的接口列表](asc_std_string.md)
