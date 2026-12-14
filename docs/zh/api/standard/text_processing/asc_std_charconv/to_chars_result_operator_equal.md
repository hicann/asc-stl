# asc::std::to_chars_result::`operator==`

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

头文件路径为：`<asc/std/charconv>`。

`asc::std::to_chars_result::operator==`逐成员比较两个转换结果：指针与错误码均相等时为true。

标准语义参考：[cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv)。

## 函数原型

所属类型：[`asc::std::to_chars_result`](to_chars_result.md)。

```cpp
// asc::std::to_chars_result 类内的声明节选；模板形参和其他成员由所属类提供。
friend constexpr bool operator==(const to_chars_result&, const to_chars_result&) noexcept;
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| 左操作数 | 输入 | 被比较的转换结果，比较不修改它。 |
| 右操作数 | 输入 | 被比较的转换结果，比较不修改它。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 对应的相等／顺序比较表达式成立时为true，否则为false。 |

## 约束说明

- 按指针与错误码双成员比较；这是类内定义的非成员友元，通过ADL查找，不以object.operator形式调用。

## 调用示例

### SIMT 编程：标记恰好占满两字符槽位的键

每线程格式化一个无符号键，用同一缓冲区的末尾指针和成功码构造期望结果。同时满足这两个条件时，键可以直接用作定宽字段。输入 `[7, 42, 100]` 的掩码为 `[0, 1, 0]`。100 的错误结果也指向槽位末尾，但错误码不同。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void mark_exact_key_width(const unsigned* keys, unsigned char* exact, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char slot[2];
    const auto actual = asc::std::to_chars(slot, slot + 2, keys[i]);
    const asc::std::to_chars_result full{slot + 2, asc::std::errc{}};
    exact[i] = actual == full;
}
```

## 关联API

- [`asc::std::to_chars_result`](to_chars_result.md)
- [本头文件的接口列表](asc_std_charconv.md)
