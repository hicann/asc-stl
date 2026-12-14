# asc::std::chrono::weekday::iso_encoding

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

头文件路径为：`<asc/std/chrono>`。

`asc::std::chrono::weekday::iso_encoding`返回ISO星期编码。星期一至星期六依次为1至6，星期日为7。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::weekday`](chrono_weekday.md)。

```cpp
// asc::std::chrono::weekday 类内的声明节选；模板形参和其他成员由所属类提供。
[[nodiscard]] constexpr unsigned int iso_encoding() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `unsigned int` | 返回ISO星期编码。星期一至星期六依次为1至6，星期日为7。 |

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。

## 调用示例

每条排程按顺序读取星期（周日为 0）。写出调度表采用的星期编号。 输入 [4, 5, 0]，按行输出 [4, 5, 7]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_weekday_iso_encoding(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned weekday = static_cast<unsigned>(input[row]);
    using Rule = asc::std::chrono::weekday;
    Rule rule{asc::std::chrono::weekday{weekday}};
    output[row] = rule.iso_encoding();
}
```

## 关联API

- [`asc::std::chrono::weekday`](chrono_weekday.md)
- [本头文件的接口列表](asc_std_chrono.md)
