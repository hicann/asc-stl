# asc::std::towctrans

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

`asc::std::towctrans` 对给定宽字符应用描述符指定的大小写转换。

标准语义参考：[cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype)。

## 函数原型

```cpp
namespace asc::std {
wint_t towctrans(wint_t value, wctrans_t descriptor) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待转换的宽字符（wint_t）；取值须可表示为宽字符或等于WEOF，等于WEOF时原样返回。 |
| `descriptor` | 输入 | 字符转换描述符（wctrans_t），由wctrans取得；指定把宽字符映射为大写或小写所用的转换规则。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `wint_t` | 返回按指定字符转换规则得到的宽字符。 |

## 约束说明

用 `wctrans` 取得转换标识。跨环境使用时，应先检查标识非零，且在取得标识的同一环境及区域设置下调用。设备端遇到未知标识时原样返回 `value`。

## 调用示例

单核调用时，`out` 至少容纳 4 个 `int`。第一个参数为 wint_t，第二个给出转换规则。toupper 将 a 转成 A，tolower 将 Z 转成 z。WEOF 在两种大小写的范围之外，原样返回。设备遇到未知名称的零描述符时保留原字符。可移植代码应先检查描述符。预期写入 `[1, 1, 1, 1]`。

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_towctrans(__gm__ int* out)
{
    const char upper[] = {'t', 'o', 'u', 'p', 'p', 'e', 'r', '\0'};
    const char lower[] = {'t', 'o', 'l', 'o', 'w', 'e', 'r', '\0'};
    const s::wctrans_t up = s::wctrans(upper);
    const s::wctrans_t down = s::wctrans(lower);
    out[0] = s::towctrans(L'a', up) == L'A';
    out[1] = s::towctrans(L'Z', down) == L'z';
    out[2] = s::towctrans(WEOF, up) == WEOF;
    const char missing[] = {'?', '\0'};
    out[3] = s::towctrans(L'A', s::wctrans(missing)) == L'A';
}
```


## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
