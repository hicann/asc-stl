# asc::std::source_location::source_location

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

`asc::std::source_location::source_location`可以创建空的位置记录，也可以从已有记录复制或移动构造。

标准语义参考：[cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location)。

## 函数原型

```cpp
constexpr source_location() noexcept = default;
constexpr source_location(const source_location&) noexcept;
constexpr source_location(source_location&&) noexcept;
```

## 参数说明

默认构造没有参数。隐式复制构造接收已有位置的 const 左值引用，隐式移动构造接收右值引用。两个形式均按值保存名称指针和无符号坐标。

## 返回值说明

无返回值。

## 约束说明

默认对象持有两个空字符串，行、列均为 0。通过 current() 指定名称和坐标。构造位置对象不会为字符串分配存储。

## 调用示例

`out` 指向可容纳 6 个 `int` 的全局内存。默认位置的行、列为零，两个名称都是空字符串。接着，从记录行 27、列 3 的具名 const 对象复制，再从具名右值移动，最终对象保留原来的坐标和空指针。预期写入 `[0, 0, 1, 27, 3, 1]`。

```cpp
#include <asc/std/source_location>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_source_location_source_location_source_location(__gm__ int* out)
{
    using Location = s::source_location;
    constexpr Location empty{};
    constexpr Location source = Location::current(nullptr, nullptr, 27, 3);
    Location copy(source);
    Location moved(static_cast<Location&&>(copy));
    out[0] = empty.line();
    out[1] = empty.column();
    out[2] = empty.file_name()[0] == '\0' && empty.function_name()[0] == '\0';
    out[3] = moved.line();
    out[4] = moved.column();
    out[5] = moved.file_name() == nullptr && moved.function_name() == nullptr;
}
```

## 关联API

- [本头文件的接口列表](asc_std_source_location.md)
