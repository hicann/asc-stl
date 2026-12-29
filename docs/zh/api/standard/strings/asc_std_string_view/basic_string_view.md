# asc::std::basic_string_view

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

`asc::std::basic_string_view`以非拥有方式观察连续字符序列。

标准语义参考：[cppreference `string_view`](https://en.cppreference.com/w/cpp/header/string_view)。

## 声明

```cpp
namespace asc::std {
template<class CharT, class Traits = char_traits<CharT>> class basic_string_view;
} // namespace asc::std
```

## 约束说明

- 本类型不拥有字符存储。原字符数组或字符串的存储须覆盖视图、指针和迭代器的全部使用期间；原存储销毁或因重分配失效后，不能继续通过视图访问。
- 对长度单独存储的字符串张量，应使用指针加长度构造，不要求输入以`'\0'`结束；范围内的嵌入空字符仍是数据。`find_first_not_of`/`find_last_not_of`与`remove_prefix`/`remove_suffix`可用于无复制地裁剪空白。须先处理查找返回`npos`的全空白情况，且移除数量不得超过当前`size()`。

- 仅使用默认 `char_traits<CharT>` 的视图提供默认哈希。使用自定义 `Traits` 时，请为哈希容器提供与其判等规则一致的哈希函数，使相等的视图得到相同的哈希值。
- 提供构造、迭代、下标访问、`remove_prefix`、`remove_suffix`、`swap`、`data`、`size`、`starts_with`、`ends_with`、完整视图比较和查找。
- [`at`](basic_string_view_at.md)、[`copy`](basic_string_view_copy.md)、[`substr`](basic_string_view_substr.md) 和带位置的 [`compare`](basic_string_view_compare.md) 仅供开启异常且可用系统 `<stdexcept>` 的纯 Host 编译单元使用。
- AI Core SIMD编程 仅支持local或generic地址空间的普通字符指针。

## 调用示例

### SIMD 根据行头选择待搬运的数据片段

每个输入行固定 96 字节。头部 32 字节中的前 4 字节标记 LEFT 或 RGHT，随后两段各有 32 字节。每核把 4 个标签字节读入局部字符数组，在控制段构造普通指针视图；匹配 RGHT 时用小写搬运接口复制右段，其余标签复制左段。输入输出分别占 96 × count、32 × count 字节，均按 32 字节对齐。若两行的左右段分别填 A/B、C/D，标签依次为 RGHT、LEFT，则输出两段 B、C。

```cpp
#include <asc/std/string_view>
#include "c_api/asc_simd.h"

__global__ __vector__ void pack_tagged_half(__gm__ unsigned char* input, __gm__ unsigned char* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const auto base = 96 * row;
    char header[4];
    for (unsigned j = 0; j < 4; ++j) {
        header[j] = static_cast<char>(input[base + j]);
    }
    const asc::std::basic_string_view<char> tag(header, 4);
    const char right[] = {'R', 'G', 'H', 'T'};
    const unsigned offset = tag == asc::std::basic_string_view<char>(right, 4) ? 64 : 32;
    __ubuf__ unsigned char staging[32];
    asc_copy_gm2ub(staging, input + base + offset, sizeof(staging));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 32 * row, staging, sizeof(staging));
    asc_sync();
}
```

### SIMT 定位填充标签的有效区间

输入以每条 6 个 char 存储标签，不含额外终止符。每线程构造指针加长度的视图，去掉首尾 ASCII 空格，输出有效区间的起始下标和长度。内嵌零字节属于数据。输入字节 [32, 65, 0, 66, 32, 32] 得到 [1, 3]，全为空格时得到 [6, 0]。

```cpp
#include <asc/std/string_view>

__global__ void trimmed_token_bounds(const char* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Tag = asc::std::basic_string_view<char>;
    const char* first = input + 6 * i;
    Tag tag(first, 6);
    const auto start = tag.find_first_not_of(' ');
    if (start == Tag::npos) {
        output[2 * i] = 6;
        output[2 * i + 1] = 0;
        return;
    }
    tag.remove_prefix(start);
    const auto end = tag.find_last_not_of(' ');
    tag.remove_suffix(tag.size() - 1 - end);
    output[2 * i] = static_cast<unsigned>(tag.data() - first);
    output[2 * i + 1] = static_cast<unsigned>(tag.size());
}
```

## 关联API

- [本头文件的接口列表](asc_std_string_view.md)
