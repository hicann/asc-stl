# asc::std::iswdigit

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

头文件路径为：`<asc/std/cwctype>`。

`asc::std::iswdigit`判断输入是否为十进制数字0至9；属于该类时返回非零值，否则返回 0。

标准语义参考：[cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype)。

## 函数原型

```cpp
namespace asc::std {
int iswdigit(wint_t value) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 宽字符的 `wint_t` 编码，也可以传入结束标记 `WEOF`。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `int` | 在设备上匹配 0–9 时返回非零值，其他值（包括 WEOF）返回 0。 |

## 约束说明

传入 wint_t 类型的宽字符值，或结束标记 WEOF。Host 要求普通输入可以用 wchar_t 表示。设备使用固定 C 规则；Host 委托给标准库并遵循它的字符分类规则。

## 调用示例

### SIMT · 从宽字符字段读取类别编号

两个十进制数字组成一个编号，非法字段写 255。输入是每项 2 个 `wint_t` 的定宽字段，按设备固定 C 区域设置处理。每线程写一项结果。码元数值 `[48, 57, 52, 50, 65300, 48]` 对应输出 `[9, 42, 255]`。

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void wide_parse_class_ids(const asc::std::wint_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int tens = input[2 * i];
    const int units = input[2 * i + 1];
    output[i] = asc::std::iswdigit(tens) && asc::std::iswdigit(units)
        ? static_cast<int>(10 * (tens - '0') + units - '0')
        : 255;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
