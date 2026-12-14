# asc::std::chrono::hh_mm_ss::is_negative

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

`asc::std::chrono::hh_mm_ss::is_negative`判断当前时长是否为负。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::hh_mm_ss`](chrono_hh_mm_ss.md)。

```cpp
// asc::std::chrono::hh_mm_ss 类内的声明节选；模板形参和其他成员由所属类提供。
[[nodiscard]] constexpr bool is_negative() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 条件成立时返回`true`，否则返回`false`。 |

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。

## 调用示例

每条记录读取一个已知毫秒数。从拆分结果读取符号字段。 输入 [3661234, -2500, 0]，按行输出 [0, 1, 0]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_hh_mm_ss_is_negative(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Parts = asc::std::chrono::hh_mm_ss<asc::std::chrono::milliseconds>;
    const Parts parts{asc::std::chrono::milliseconds{input[row]}};
    output[row] = parts.is_negative();
}
```

## 关联API

- [`asc::std::chrono::hh_mm_ss`](chrono_hh_mm_ss.md)
- [本头文件的接口列表](asc_std_chrono.md)
