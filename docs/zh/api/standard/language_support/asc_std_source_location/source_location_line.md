# asc::std::source_location::line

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

头文件路径为：`<asc/std/source_location>`。

`asc::std::source_location::line`返回源代码位置的行号。

标准语义参考：[cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location)。

## 函数原型

所属类型：[`asc::std::source_location`](source_location.md)。

```cpp
[[nodiscard]] constexpr uint_least32_t line() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `uint_least32_t` | 返回源代码位置的行号。 |

## 约束说明

默认构造的位置返回 0。`current` 的第三个实参指定行号；省略时，支持行号内建函数的编译器记录调用所在的行。

## 调用示例

`out` 指向可容纳 2 个 `int` 的全局内存。line() 无参数，返回能表示至少 32 位无符号整数的行号类型。第一项核对调用所在的行，即使代码移到另一个文件也成立。第二项说明显式传入行号 0 会原样保留。预期写入 `[1, 0]`。

```cpp
#include <asc/std/source_location>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_source_location_source_location_line(__gm__ int* out)
{
    constexpr unsigned expected = __LINE__ + 1;
    constexpr auto captured = s::source_location::current();
    constexpr auto zero = s::source_location::current(nullptr, nullptr, 0);
    out[0] = captured.line() == expected;
    out[1] = zero.line();
}
```

## 关联API

- [`asc::std::source_location`](source_location.md)
- [本头文件的接口列表](asc_std_source_location.md)
