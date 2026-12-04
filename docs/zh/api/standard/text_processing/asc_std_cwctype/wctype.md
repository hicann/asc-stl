# asc::std::wctype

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

`asc::std::wctype` 将小写属性名查为分类描述符，再传给 iswctype。

标准语义参考：[cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype)。

## 函数原型

```cpp
namespace asc::std {
wctype_t wctype(const char* property) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `property` | 输入 | 指向以空字符结尾的名称字符串，例如 `"digit"`。将返回的标识传给 `iswctype`。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `wctype_t` | 名称受当前区域设置支持时返回对应描述符；未知名称返回0。 |

## 约束说明

用以空字符结尾的窄字符串传入分类名。设备按大小写匹配 `alnum`、`alpha`、`blank`、`cntrl`、`digit`、`graph`、`lower`、`print`、`punct`、`space`、`upper` 和 `xdigit`。其他名称返回 0。Host 按当前 C 区域设置查询。

## 调用示例

单核调用时，`out` 至少容纳 5 个 `int`。参数是以零结尾的 char 数组。名称 digit 对应有效分类标识。多一个 s 变成 digits，设备无法识别，返回零。另检查有效的 xdigit、空字符串与空指针。后两项只演示设备实现对无效名称返回 0 的行为。预期写入 `[1, 0, 1, 0, 0]`。

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_wctype(__gm__ int* out)
{
    const char digit[] = {'d', 'i', 'g', 'i', 't', '\0'};
    const char unknown[] = {'d', 'i', 'g', 'i', 't', 's', '\0'};
    out[0] = s::wctype(digit) != 0;
    out[1] = s::wctype(unknown) != 0;
    const char empty[] = {'\0'};
    const char alternate[] = {'x', 'd', 'i', 'g', 'i', 't', '\0'};
    out[2] = s::wctype(alternate) != 0;
    out[3] = s::wctype(empty) != 0;
    out[4] = s::wctype(nullptr) != 0;
}
```


## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
