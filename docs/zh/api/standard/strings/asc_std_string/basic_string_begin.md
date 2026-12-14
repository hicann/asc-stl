# asc::std::basic_string::begin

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

`asc::std::basic_string::begin`返回指向首元素的迭代器。

标准语义参考：[cppreference `string`](https://en.cppreference.com/w/cpp/header/string)。

## 函数原型

所属类型：[`asc::std::basic_string`](basic_string.md)。

### 原型1

```cpp
// asc::std::basic_string 类内的声明节选；模板形参和其他成员由所属类提供。
const_iterator begin() const noexcept;
```

### 原型2

```cpp
// asc::std::basic_string 类内的声明节选；模板形参和其他成员由所属类提供。
iterator begin() noexcept;
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

无参数。

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `const_iterator` | 返回指向首元素的迭代器。 |
| 原型2 | `iterator` | 返回指向首元素的迭代器。 |

## 约束说明

- 返回的指针、引用或迭代器借用当前字符串的字符存储；字符串析构或导致重分配的操作使其失效。使用前须确认对象及相应元素仍存活，不能跨扩容保存该借用结果。

- basic_string<char,Traits,A>显式allocator构造。
- plain/local字符来源的append/push_back/clear。
- size/capacity/data/c_str/迭代/索引与析构。
- 仅容量充足和不抛出异常域。

## 调用示例

每线程读取一个 4 字节 ASCII 标签，遇到零就结束。每线程使用独立的 64 字节 GM 工作区，调用者须提供至少 64 × count 字节。遍历标签，输出大写化后字节的 ASCII 校验和。 输入 “ab”、填满字段的 “xyzz”、全零字段，得到 [131, 357, 0]。

```cpp
#include <asc/std/string>
#include <asc/std/cstddef>
#include <asc/memory>

using Alloc = asc::arena_allocator<char>;
using Label = asc::std::basic_string<char, asc::std::char_traits<char>, Alloc>;

__global__ void labels_basic_string_begin(const char* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    asc::monotonic_arena arena(workspace + 64 * row, 64);
    Alloc alloc{arena};
    Label tag{alloc};
    for (unsigned k = 0; k < 4; ++k) {
        const char c = input[4 * row + k];
        if (c == 0) {
            break;
        }
        tag.push_back(c);
    }
    for (auto it = tag.begin(); it != tag.end(); ++it) {
        *it = static_cast<char>(*it - 'a' + 'A');
    }
    const Label& ready = tag;
    int sum = 0;
    for (auto it = ready.begin(); it != ready.end(); ++it) {
        sum += *it;
    }
    output[row] = sum;
}
```

## 关联API

- [`asc::std::basic_string`](basic_string.md)
- [本头文件的接口列表](asc_std_string.md)
