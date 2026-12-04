# asc::std::towlower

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

`asc::std::towlower`将大写字母转换为对应小写字母；无对应转换时返回原值。

标准语义参考：[cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype)。

## 函数原型

```cpp
namespace asc::std {
wint_t towlower(wint_t value) noexcept;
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
| `wint_t` | 将 A–Z 映射到 a–z；设备对其他输入保留原值，包括 WEOF。 |

## 约束说明

传入 wint_t 类型的宽字符值，或结束标记 WEOF。Host 要求普通输入可以用 wchar_t 表示。设备使用固定 C 规则；Host 委托给标准库并遵循它的字符分类规则。

## 调用示例

单核调用时，`out` 至少容纳 6 个 `int`。参数与返回值的类型均为 wint_t。将 A、Z 转为 a、z，已经是小写的 a 保持原值。数字字符 7 保持编码 55。宽字符结束标记 WEOF 原样返回，最后一项比较为真。另检查有效的非 ASCII 宽字符 U+00C9。此实现保留原宽字符值。预期写入 `[97, 122, 97, 55, 1, 1]`。

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_towlower(__gm__ int* out)
{
    out[0] = static_cast<int>(s::towlower(L'A'));
    out[1] = static_cast<int>(s::towlower(L'Z'));
    out[2] = static_cast<int>(s::towlower(L'a'));
    out[3] = static_cast<int>(s::towlower(L'7'));
    out[4] = s::towlower(WEOF) == WEOF;
    out[5] = s::towlower(0xc9u) == 0xc9u;
}
```


## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
