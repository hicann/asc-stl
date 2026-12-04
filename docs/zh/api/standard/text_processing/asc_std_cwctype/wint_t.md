# asc::std::wint_t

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

宽字符分类和转换函数用 `wint_t` 接收字符或输入结束标记 `WEOF`。大小写转换也返回 `wint_t`，分类判断则返回 `int`。

## 声明

Host 复用系统类型。

```cpp
namespace asc::std {
using wint_t = ::std::wint_t;
}
```

设备使用以下声明。

```cpp
namespace asc::std {
using wint_t = unsigned int;
}
```

## 约束说明

跨环境传给分类或转换函数的值，应可表示为 wchar_t 或等于 WEOF。设备采用固定 C 字符规则。存得下一个字符并不等于该字符属于某个分类。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。用 wint_t 分别保存普通数字、非 ASCII 字符 U+00E9 和 WEOF。设备将 9 归为数字，固定 C 字符规则不把 U+00E9 归为字母。WEOF 能独立保存，转换后保持不变。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_wint_t(__gm__ int* out)
{
    const s::wint_t digit = L'9';
    const s::wint_t accented = 0x00e9u;
    const s::wint_t end = WEOF;
    out[0] = s::iswdigit(digit) != 0;
    out[1] = s::iswalpha(accented) != 0;
    out[2] = s::towlower(end) == end;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
- [同名接口在 cwchar 中的用法](../asc_std_cwchar/wint_t.md)
