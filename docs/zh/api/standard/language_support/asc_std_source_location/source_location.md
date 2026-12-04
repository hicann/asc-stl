# asc::std::source_location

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

`asc::std::source_location`保存调用点的文件、函数、行和列信息。

标准语义参考：[cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location)。

## 声明

```cpp
namespace asc::std {
class source_location;
} // namespace asc::std
```

## 约束说明

默认构造时，两个名称都指向空字符串，行和列均为 0。调用 `current()` 可记录调用处的位置；编译器无法提供列号时，`column()` 返回 0。

## 调用示例

`out` 指向可容纳 3 个 `int` 的全局内存。默认构造的对象把行号置为 0。current 接收两个名称指针和两个无符号整数；这里显式将两个名称都设为 `nullptr`，并记录第 27 行第 3 列。按值复制后，这两个数字保留下来。预期写入 `[0, 27, 3]`。

```cpp
#include <asc/std/source_location>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_source_location_source_location(__gm__ int* out)
{
    using Location = s::source_location;
    constexpr Location empty{};
    constexpr auto site = Location::current(nullptr, nullptr, 27, 3);
    constexpr Location copy = site;
    out[0] = empty.line();
    out[1] = copy.line();
    out[2] = copy.column();
}
```

## 关联API

- [本头文件的接口列表](asc_std_source_location.md)
