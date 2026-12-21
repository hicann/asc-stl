# asc::std::basic_string::`operator[]`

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

`asc::std::basic_string::operator[]`在调用方保证索引有效时访问指定元素。

标准语义参考：[cppreference `string`](https://en.cppreference.com/w/cpp/header/string)。

## 函数原型

所属类型：[`asc::std::basic_string`](basic_string.md)。

### 原型1

```cpp
// asc::std::basic_string 类内的声明节选；模板形参和其他成员由所属类提供。
const_reference operator[](size_type index) const noexcept;
```

### 原型2

```cpp
// asc::std::basic_string 类内的声明节选；模板形参和其他成员由所属类提供。
reference operator[](size_type index) noexcept;
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `index` | 输入 | 字符下标，须满足 `index <= size()`。`index == size()` 时访问终止字符。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `index` | 输入 | 字符下标，须满足 `index <= size()`。`index == size()` 时访问终止字符。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `const_reference` | 返回指定索引处的元素引用或代理值；索引必须有效。 |
| 原型2 | `reference` | 返回指定索引处的元素引用或代理值；索引必须有效。 |

## 约束说明

- 开启库断言时检查上界。允许读取终止字符，不得将它改为非零值。
- 返回的指针、引用或迭代器借用当前字符串的字符存储；字符串析构或导致重分配的操作使其失效。使用前须确认对象及相应元素仍存活，不能跨扩容保存该借用结果。

- basic_string<char,Traits,A>显式allocator构造。
- plain/local字符来源的append/push_back/clear。
- size/capacity/data/c_str/迭代/索引与析构。
- 仅容量充足和不抛出异常域。

## 调用示例

每线程读取一个 4 字节 ASCII 标签，遇到零就结束。每线程使用独立的 64 字节 GM 工作区，调用者须提供至少 64 × count 字节。大写化后回读首字符的 ASCII 值；空标签输出 0，输入只含小写 ASCII。 输入 “ab”、填满字段的 “xyzz”、全零字段，得到 [65, 88, 0]。

```cpp
#include <asc/std/string>
#include <asc/std/cstddef>
#include <asc/memory>

using Alloc = asc::arena_allocator<char>;
using Label = asc::std::basic_string<char, asc::std::char_traits<char>, Alloc>;

__global__ void labels_basic_string_operator_subscript(const char* input, int* output, unsigned char* workspace, unsigned count)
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
    if (tag.empty()) {
        output[row] = 0;
    } else {
        const Label& ready = tag;
        tag[0] = static_cast<char>(tag[0] - 'a' + 'A');
        output[row] = static_cast<unsigned char>(ready[0]);
    }
}
```

## 关联API

- [`asc::std::basic_string`](basic_string.md)
- [本头文件的接口列表](asc_std_string.md)
