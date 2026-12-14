# asc::std::to_chars_result::operator bool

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

`asc::std::to_chars_result::operator bool`返回转换是否无错误发生：`ec == errc{}`时为true，支持条件判断惯用法。

标准语义参考：[cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv)。

## 函数原型

```cpp
explicit asc::std::to_chars_result::operator bool() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | ec等于errc{}（没有转换错误）时为true。 |

## 约束说明

- 结果为true当且仅当错误码等于默认构造的errc。

## 调用示例

### SIMT 编程：筛选能装入短槽位的标签

输出层为每个标签预留两个十进制字符。每个线程试写一项并用结果的显式布尔转换判断是否成功，成功写实际占用长度，失败写 0。输入 `[0, 42, 100, -1, -12]`，输出长度 `[1, 2, 0, 2, 0]`。失败时不读取临时缓冲区。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void select_short_labels(const int* labels, int* lengths, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char slot[2];
    const auto converted = asc::std::to_chars(slot, slot + 2, labels[i]);
    lengths[i] = converted ? static_cast<int>(converted.ptr - slot) : 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_charconv.md)
