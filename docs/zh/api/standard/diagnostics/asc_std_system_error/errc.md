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

### SIMT 编程 · 解析定宽像素字段

每个线程把 3 个 ASCII 字节解析为一个 8 位像素。输入占 `3 × count` 字节，每项不带结束符。`from_chars` 返回 `errc`，Kernel 还检查是否读完整个字段。结果和整型状态各占 `count` 项，使用一维网格覆盖所有字段。

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>
#include <asc/std/system_error>

__global__ void parse_pixels(const char* fields, unsigned char* pixels, int* status, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* first = fields + 3 * i;
    const char* last = first + 3;
    unsigned char pixel = 0;
    const auto parsed = asc::std::from_chars(first, last, pixel);
    auto ec = parsed.ec;
    if (ec == asc::std::errc{} && parsed.ptr != last) {
        ec = asc::std::errc::invalid_argument;
    }
    pixels[i] = ec == asc::std::errc{} ? pixel : 0;
    status[i] = static_cast<int>(ec);
}
```

字段 `"012"`、`"12x"`、`"256"` 得到像素 `[12, 0, 0]`、状态 `[0, 22, 34]`。第二项只解析了前两位，第三项超过 255。

## 关联API

[错误条件类型查询](is_error_condition_enum.md)、[字符转换中的 errc](../../text_processing/asc_std_charconv/errc.md)、[本头文件的接口列表](asc_std_system_error.md)
