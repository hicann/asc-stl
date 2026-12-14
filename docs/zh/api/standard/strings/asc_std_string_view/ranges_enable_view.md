# asc::std::ranges::enable_view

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

`asc::std::ranges::enable_view<basic_string_view<C,T>>`由`<asc/std/string_view>`提供，源于C++20的视图登记，ASC-STL在C++17及C++20均提供

标准语义参考：[cppreference `string_view`](https://en.cppreference.com/w/cpp/header/string_view)。

## 声明

```cpp
namespace asc::std::ranges {
template<class CharT, class Traits>
inline constexpr bool enable_view<asc::std::basic_string_view<CharT, Traits>> = true;
} // namespace asc::std::ranges
```

这是变量模板特化，值为`true`，表示该类型满足相应视图／借用区间登记。

## 约束说明

- 源于C++20的视图登记，ASC-STL在C++17及C++20均提供。

## 调用示例

### SIMT 按值传递视图并去掉字段前缀

每条输入标签包含 6 个字符。处理函数接受登记为 view 的类型并按值接收副本。找到冒号时移除前缀并返回剩余视图。原视图仍给出整条标签的起点。输入 "op:add"、"nospec" 时，字段偏移依次为 3、0，长度分别为 3 和 6。

```cpp
#include <asc/std/string_view>

template <class View>
CANN_ASC_STL_API View after_colon(View tag)
{
    static_assert(asc::std::ranges::enable_view<View>);
    const auto pos = tag.find(':');
    if (pos != View::npos) {
        tag.remove_prefix(pos + 1);
    }
    return tag;
}

__global__ void value_suffix(const char* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::string_view record(input + 6 * i, 6);
    const auto field = after_colon(record);
    output[2 * i] = static_cast<unsigned>(field.data() - record.data());
    output[2 * i + 1] = static_cast<unsigned>(field.size());
}
```

## 关联API

- [本头文件的接口列表](asc_std_string_view.md)
