# `asc::std::operator==`（string_view）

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

按照字符特性`T`比较字符序列内容和长度。顺序比较使用字典序。三个形式分别接受两个视图，以及单侧可隐式转换为视图的值；不比较指针地址。

## 函数原型

以下为`asc::std`命名空间中的函数模板声明；执行空间宏已省略。

```cpp
template<class C, class T>
constexpr bool operator==(basic_string_view<C, T> left, basic_string_view<C, T> right) noexcept;

template<class C, class T, int = 1>
constexpr bool operator==(basic_string_view<C, T> left, type_identity_t<basic_string_view<C, T>> right) noexcept;

template<class C, class T, unsigned int = 2>
constexpr bool operator==(type_identity_t<basic_string_view<C, T>> left, basic_string_view<C, T> right) noexcept;
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 比较的左操作数，比较不修改它。 |
| `right` | 输入 | 比较的右操作数，比较不修改它。 |

`C`是字符类型，`T`是字符特性类型。未命名整数模板参数仅用于区分重载，无需显式传入。

## 返回值说明

返回`bool`，比较关系成立时为`true`，否则为`false`。

## 约束说明

- 视图引用的字符区间在调用期间必须可读且存活；字符串字面量转换按其终止符确定长度。
- AI Core SIMD编程中，普通字符指针适用于local或generic地址空间。

- 在 CANN 9.2.2 的 AIV 核中，直接书写的 `"OK"` 具有 GM 地址空间。下面的 SIMD 示例用局部字符数组构造两个视图，使比较的两侧都满足地址空间要求。

## 调用示例

### SIMD 将分块标签展开为逐元素掩码

每个输入标签为 2 个无终止符的 char，每个输出分块有 8 个 unsigned。一个核将标签复制到自己的局部数组，在控制段用 == 匹配 "OK"，再由向量函数把匹配值广播给整块。输入 "OK"、"NO" 对应连续 8 个 1、8 个 0。输出按 32 字节对齐。

```cpp
#include <asc/std/string_view>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_mask(__ubuf__ unsigned* dst, unsigned flag)
{
    unsigned length = 8;
    vector_bool active = asc_update_mask_b32(length);
    vector_uint32_t v;
    asc_duplicate_scalar(v, flag, active);
    asc_storealign(dst, v, active);
}

__global__ __vector__ void expand_tile_tag(__gm__ char* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const char label[] = {input[2 * row], input[2 * row + 1]};
    const asc::std::string_view tag(label, 2);
    const char accepted[] = {'O', 'K'};
    const unsigned flag = tag == asc::std::string_view(accepted, 2);
    __ubuf__ unsigned mask[8];
    fill_mask(mask, flag);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, mask, sizeof(mask));
    asc_sync();
}
```

### SIMT 匹配可使用通配标记的类别键

每条记录由两个相邻的两字符类别键组成。两个视图相等，或任一侧是字面量 `"**"`，即判为匹配。输入键对 `(A1,A1)`、`(A1,B2)`、`(**,B2)`、`(A1,**)` 得到 [1, 0, 1, 1]。两字符键均不需要终止符。

```cpp
#include <asc/std/string_view>

__global__ void match_class_keys(const char* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* keys = input + 4 * i;
    const asc::std::string_view left(keys, 2);
    const asc::std::string_view right(keys + 2, 2);
    output[i] = left == right || left == "**" || "**" == right;
}
```

## 相关比较接口

原混合页面中的其他类型重载现分别收录于：[variant](../../utilities/asc_std_variant/operator_equal.md)、[array](../../containers/asc_std_array/operator_equal.md)、[optional](../../utilities/asc_std_optional/operator_equal.md)、[pair](../../utilities/asc_std_utility/pair_operator_equal.md)、[scoped_allocator](../../memory_management/asc_std_scoped_allocator/operator_equal.md)、[complex](../../numerics/asc_std_complex/operator_equal.md)、[philox_engine](../../numerics/asc_std_random/philox_engine_operator_equal.md)、[uniform_real_distribution](../../numerics/asc_std_random/uniform_real_distribution_operator_equal.md)、[uniform_real_distribution_param_type](../../numerics/asc_std_random/uniform_real_distribution_param_type_operator_equal.md)。
