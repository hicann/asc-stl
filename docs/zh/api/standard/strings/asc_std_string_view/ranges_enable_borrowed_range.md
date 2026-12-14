# asc::std::ranges::enable_borrowed_range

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

头文件路径为：`<asc/std/string_view>`。

`asc::std::ranges::enable_borrowed_range<basic_string_view<C,T>>`由`<asc/std/string_view>`提供，源于C++20的借用区间登记，ASC-STL在C++17及C++20均提供

标准语义参考：[cppreference `string_view`](https://en.cppreference.com/w/cpp/header/string_view)。

## 声明

```cpp
namespace asc::std::ranges {
template<class CharT, class Traits>
inline constexpr bool enable_borrowed_range<asc::std::basic_string_view<CharT, Traits>> = true;
} // namespace asc::std::ranges
```

这是变量模板特化，值为`true`，表示该类型满足相应视图／借用区间登记。

## 约束说明

- borrowed_range仅表示迭代器不依赖视图对象本身，不延长外部字符存储的生存期；底层字符仍须在访问期间有效。

- 源于C++20的借用区间登记，ASC-STL在C++17及C++20均提供。

## 调用示例

### SIMT 取回临时标签视图的分隔符位置

辅助函数只对已登记的可借用范围返回迭代器。每线程传入一条 4 字节记录的临时视图，随后用返回指针计算首个斜杠的位置；原始输入缓冲区保持存活。未找到时返回尾后位置 4。输入 "a/bc"、"node" 得到 [1, 4]。

```cpp
#include <asc/std/string_view>

template <class Range>
CANN_ASC_STL_API auto delimiter(Range tag)
{
    static_assert(asc::std::ranges::enable_borrowed_range<Range>);
    auto it = tag.begin();
    while (it != tag.end() && *it != '/') {
        ++it;
    }
    return it;
}

__global__ void find_tag_delimiter(const char* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* first = input + 4 * i;
    const char* slash = delimiter(asc::std::string_view(first, 4));
    output[i] = static_cast<unsigned>(slash - first);
}
```

## 关联API

- [本头文件的接口列表](asc_std_string_view.md)
