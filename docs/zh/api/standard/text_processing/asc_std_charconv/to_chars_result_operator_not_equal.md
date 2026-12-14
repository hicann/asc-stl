# asc::std::to_chars_result::`operator!=`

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

`asc::std::to_chars_result::operator!=`为相等比较的逻辑否定。

标准语义参考：[cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv)。

## 函数原型

所属类型：[`asc::std::to_chars_result`](to_chars_result.md)。

```cpp
// asc::std::to_chars_result 类内的声明节选；模板形参和其他成员由所属类提供。
friend constexpr bool operator!=(const to_chars_result&, const to_chars_result&) noexcept;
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

- 结果为相等比较的取反，恒不抛出。

## 调用示例

### SIMT 编程：标记需要重新排版的符号键

下游要求每个十进制键恰好占 3 字符。一个线程格式化一个有符号键，并用 `!=` 与三个字符全部写入且成功的期望结果比较。短字段要补齐，长字段要扩容，两者均标 1。输入 `[-12, 7, 1234, 100]`，输出 `[0, 1, 1, 0]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void flag_variable_width_keys(const int* keys, unsigned char* needs_layout, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char slot[3];
    const auto actual = asc::std::to_chars(slot, slot + 3, keys[i]);
    const asc::std::to_chars_result expected{slot + 3, asc::std::errc{}};
    needs_layout[i] = actual != expected;
}
```

## 关联API

- [`asc::std::to_chars_result`](to_chars_result.md)
- [本头文件的接口列表](asc_std_charconv.md)
