# WEOF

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

WEOF 是宽字符输入的结束或错误标记。调用宽字符分类或转换函数时可将它作为 wint_t 参数传入。

## 声明

系统已提供 WEOF 时保留其定义。头文件未见既有定义时使用下列宏。

```cpp
#define WEOF (static_cast<asc::std::wint_t>(-1))
```

## 约束说明

把输入结果保存在 wint_t 中并与 WEOF 比较。先窄化成 wchar_t 或 char 可能丢失哨兵与正常字符的区别。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。宽字符输入结束标记 WEOF 与空字符不同。它不属于字母类，进行大小写转换时保留原值。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_weof(__gm__ int* out)
{
    const s::wint_t marker = WEOF;
    out[0] = marker != static_cast<s::wint_t>(L'\0');
    out[1] = s::iswalpha(marker) != 0;
    out[2] = s::towupper(marker) == marker;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
- [同名接口在 cwchar 中的用法](../asc_std_cwchar/weof.md)
