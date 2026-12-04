# asc::std::iswctype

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

`asc::std::iswctype` 检查给定宽字符是否属于描述符指定的类。

标准语义参考：[cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype)。

## 函数原型

```cpp
namespace asc::std {
int iswctype(wint_t value, wctype_t descriptor) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待分类的宽字符（wint_t）；取值须可表示为宽字符或等于WEOF，等于WEOF时结果为0。 |
| `descriptor` | 输入 | 字符分类描述符（wctype_t），由wctype取得；指定参与判断的分类类别（如字母、数字、空白）。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `int` | 字符属于描述符指定的类时返回非零。设备对不匹配的字符和 WEOF 返回 0。 |

## 约束说明

用 `wctype` 取得分类标识。跨环境使用时，应先检查标识非零，且在取得标识的同一环境及区域设置下调用。设备端遇到未知标识返回 0。

## 调用示例

单核调用时，`out` 至少容纳 4 个 `int`。第一个参数是 wint_t 字符编码，第二个是 wctype_t 分类标识。digit 匹配 '0'，字母 A 和结束标记 WEOF 都不匹配。设备对未知名称的零描述符返回 0；可移植代码先检查描述符是否有效。预期写入 `[1, 0, 0, 0]`。

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_iswctype(__gm__ int* out)
{
    const char digit[] = {'d', 'i', 'g', 'i', 't', '\0'};
    const s::wctype_t category = s::wctype(digit);
    out[0] = s::iswctype(L'0', category) != 0;
    out[1] = s::iswctype(L'A', category) != 0;
    out[2] = s::iswctype(WEOF, category) != 0;
    const char missing[] = {'?', '\0'};
    out[3] = s::iswctype(L'9', s::wctype(missing)) != 0;
}
```


## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
