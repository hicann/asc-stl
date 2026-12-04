# asc::std::errc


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

`<asc/std/system_error>` 公开一个作用域枚举。以下三个带名字的值是本库提供的错误条件，`<asc/std/charconv>` 的转换结果也使用同一类型。

| 枚举成员 | int 值 | 含义 |
| --- | ---: | --- |
| `invalid_argument` | 22 | 输入无法按所要求的形式解释。 |
| `result_out_of_range` | 34 | 结果超出目标类型的表示范围。 |
| `value_too_large` | 75 | 数值过大，例如输出缓冲区容纳不下转换后的文本。 |

## 声明

```cpp
namespace asc::std {
enum class errc {
    invalid_argument = 22,
    result_out_of_range = 34,
    value_too_large = 75
};
}
```

## 约束说明

在 C++17 和 C++20 中，枚举值之间可直接比较。写入 int 状态槽时使用显式转换。`errc{}` 值初始化为零，字符转换函数以此表示成功。

## 调用示例

以一个 AI Core 执行，out 指向可写 6 个 int 的全局内存。前四项依次读取零值和三个错误条件。后两项检查零值是否与成功值相等，以及输入错误是否与范围错误不同。预期写入 `[0, 22, 34, 75, 1, 1]`。

```cpp
#include <asc/std/system_error>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_system_error_errc(__gm__ int* out)
{
    using E = s::errc;
    constexpr E conditions[] = {E{}, E::invalid_argument, E::result_out_of_range, E::value_too_large};
    for (int i = 0; i < 4; ++i) {
        out[i] = static_cast<int>(conditions[i]);
    }
    out[4] = conditions[0] == E{};
    out[5] = conditions[1] != conditions[2];
}
```

## 关联API

[错误条件类型查询](is_error_condition_enum.md)、[字符转换中的 errc](../../text_processing/asc_std_charconv/errc.md)、[本头文件的接口列表](asc_std_system_error.md)
