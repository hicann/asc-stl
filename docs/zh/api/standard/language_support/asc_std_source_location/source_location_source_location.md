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

### SIMT · 构造待发布的诊断记录

每个线程读取一个分块号。负数时复制描述规则的源码位置，正常时默认构造空位置。随后将待发布的位置移动构造到诊断记录中，各写一对行列坐标。输入 `[3, -1]` 得到 `[(0, 0), (24, 6)]`。输入和输出分别有 `count` 个整数和 `2 × count` 个无符号整数。使用一维网格覆盖全部诊断槽。

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>
#include <asc/std/utility>

__global__ void init_trace_slots(const int* values, unsigned* audit, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Location = asc::std::source_location;
    struct TraceRecord {
        Location site;
    };
    constexpr auto rule = Location::current("tile.rules", "id", 24, 6);
    Location pending = values[i] < 0 ? Location{rule} : Location{};
    TraceRecord published{asc::std::move(pending)};
    audit[2 * i] = published.site.line();
    audit[2 * i + 1] = published.site.column();
}
```

## 关联API

- [本头文件的接口列表](asc_std_source_location.md)
