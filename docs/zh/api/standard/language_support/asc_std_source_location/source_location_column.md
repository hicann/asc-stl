# asc::std::source_location::column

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

`asc::std::source_location::column`返回源代码位置的列号。

标准语义参考：[cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location)。

## 函数原型

所属类型：[`asc::std::source_location`](source_location.md)。

```cpp
[[nodiscard]] constexpr uint_least32_t column() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `uint_least32_t` | 返回源代码位置的列号。 |

## 约束说明

默认构造的位置返回 0。显式给定的值按原样保留。缺少列号内建函数时自动捕获的列为 0。

## 调用示例

### SIMT · 将规则错误映射到模型描述的列

生成的算子保留规则文件第 18 行两项约束的原始列。状态 `[0, 2, 1]` 得到列 `[0, 19, 7]`，0 表示没有错误。这里显式传入列号，默认捕获的列号取决于编译器。使用一维网格覆盖 `count` 条记录，输入与各输出缓冲区独立。

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

__global__ void map_rule_columns(const int* values, unsigned* audit, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr auto pad_rule = asc::std::source_location::current("tile.rules", "pad", 18, 7);
    constexpr auto stride_rule = asc::std::source_location::current("tile.rules", "stride", 18, 19);
    const int code = values[i];
    audit[i] = code == 1 ? pad_rule.column() : (code == 2 ? stride_rule.column() : 0);
}
```

## 关联API

- [`asc::std::source_location`](source_location.md)
- [本头文件的接口列表](asc_std_source_location.md)
