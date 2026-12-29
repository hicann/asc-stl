# asc::std::u8string_view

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

`asc::std::u8string_view`提供相应字符类型的非拥有字符串视图别名。

该接口自C++20+ 模式起提供。

标准语义参考：[cppreference `string_view`](https://en.cppreference.com/w/cpp/header/string_view)。

## 声明

```cpp
namespace asc::std {
using u8string_view = basic_string_view<char8_t>;
} // namespace asc::std
```

## 约束说明

- 本类型不拥有字符存储。原字符数组或字符串的存储须覆盖视图、指针和迭代器的全部使用期间；原存储销毁或因重分配失效后，不能继续通过视图访问。

- 提供构造、迭代、下标访问、`remove_prefix`、`remove_suffix`、`swap`、`data`、`size`、`starts_with`、`ends_with`、完整视图比较和查找。
- [`at`](basic_string_view_at.md)、[`copy`](basic_string_view_copy.md)、[`substr`](basic_string_view_substr.md) 和带位置的 [`compare`](basic_string_view_compare.md) 仅供开启异常且可用系统 `<stdexcept>` 的纯 Host 编译单元使用。
- AI Core SIMD编程 仅支持local或generic地址空间的普通字符指针。

- `asc::std::u8string_view` 使用 C++20 的 `char8_t`。C++17 可以包含本头文件，使用这个别名需要启用 C++20。

## 调用示例

### SIMT 定位 UTF-8 路径字段的字节边界

每条记录占 5 个 char8_t 码元，指针加长度构造，无需终止符。各线程返回首个 ASCII 斜杠的码元下标，没有斜杠时返回 5。猫的 UTF-8 编码占 3 个码元，因此“猫/X”得到 3；“abcde”得到 5。该示例使用 C++20。

```cpp
#include <asc/std/string_view>

__global__ void utf8_field_end(const char8_t* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::u8string_view path(input + 5 * i, 5);
    const auto end = path.find(u8'/');
    output[i] = static_cast<unsigned>(end == asc::std::u8string_view::npos ? path.size() : end);
}
```

## 关联API

- [本头文件的接口列表](asc_std_string_view.md)
