# asc::std::char_traits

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

`asc::std::char_traits`定义字符比较、复制和长度计算的操作策略。

标准语义参考：[cppreference `string_view`](https://en.cppreference.com/w/cpp/header/string_view)。

## 声明

```cpp
namespace asc::std {
template<class CharT> class char_traits;
} // namespace asc::std
```

## 约束说明

- 元素个数大于零时，源和目标区间均须有效。`move` 允许区间重叠，也支持在常量求值时跨数组移动。`copy` 要求两个区间不重叠。二者都返回原目标指针。
- 提供字符类型及整数表示类型，以及assign、eq、lt、compare、length、find、move、copy等静态字符操作；它本身不保存字符串视图或拥有字符存储。
- AI Core SIMD编程 仅支持local或generic地址空间的普通字符指针。
- `compare` 按顺序最多比较 `count` 个码元。首个不同码元按 `lt` 决定顺序，全部相等时返回零。对于 `char16_t` 和 `char32_t`，`0x00FF` 排在 `0x0100` 之前。对于 `wchar_t`，按 `wchar_t` 的值比较。

## 调用示例

### SIMT 移除标签的命名空间前缀

每条记录和每条输出固定 6 个 char。每线程用 copy 读入一行，用 find 查找第一个冒号；找到后用 move 将其后的字节前移，再用 assign 将尾部填为空格。move 允许源和目的重叠。输入 "a:relu" 得到 "relu  "，"linear" 保持原样。

```cpp
#include <asc/std/string_view>

__global__ void strip_namespace(const char* input, char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Traits = asc::std::char_traits<char>;
    char tag[6];
    Traits::copy(tag, input + 6 * i, 6);
    const char* colon = Traits::find(tag, 6, ':');
    if (colon != nullptr) {
        const auto length = (tag + 6) - (colon + 1);
        Traits::move(tag, colon + 1, length);
        Traits::assign(tag + length, 6 - length, ' ');
    }
    Traits::copy(output + 6 * i, tag, 6);
}
```

## 关联API

- [本头文件的接口列表](asc_std_string_view.md)
