# asc::std::is_gteq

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

头文件路径为：`<asc/std/compare>`。

`asc::std::is_gteq` 计算 `value >= 0`，返回 bool，表示比较结果是否大于或等于零。

标准语义参考：[cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare)。

## 函数原型

```cpp
namespace asc::std {
constexpr bool is_gteq(partial_ordering value) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待检查的 `partial_ordering` 比较结果，例如 `partial_ordering::less`。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 传入 `greater`、`equivalent` 时返回 `true`，其他结果返回 `false`。 |

## 约束说明

- `weak_ordering`和`strong_ordering`可隐式转换后传入；对`partial_ordering::unordered`，本函数返回`false`。

## 调用示例

单核调用时，`out` 至少容纳 6 个 `int`。参数类型是 partial_ordering。依次检查 less、equivalent、greater、unordered 是否表示“大于或等价”。unordered 的结果是 0。最后两个参数分别由 strong_ordering 和 weak_ordering 转换为 partial_ordering。预期写入 `[0, 1, 1, 0, 1, 1]`。

```cpp
#include <asc/std/compare>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_compare_is_gteq(__gm__ int* out)
{
    using P = s::partial_ordering;
    out[0] = s::is_gteq(P::less);
    out[1] = s::is_gteq(P::equivalent);
    out[2] = s::is_gteq(P::greater);
    out[3] = s::is_gteq(P::unordered);
    out[4] = s::is_gteq(s::strong_ordering::equal);
    out[5] = s::is_gteq(s::weak_ordering::greater);
}
```

## 关联API

- [本头文件的接口列表](asc_std_compare.md)
