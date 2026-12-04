# asc::std::wctype_t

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

`asc::std::wctype_t` 保存 wctype 返回的宽字符分类描述符。

标准语义参考：[cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype)。

## 声明

Host 使用系统标准库定义的类型。

```cpp
namespace asc::std {
using wctype_t = ::std::wctype_t;
}
```

设备端使用 `unsigned int`。

```cpp
namespace asc::std {
using wctype_t = unsigned int;
}
```

## 约束说明

保存同一环境中 `wctype` 返回的标识，查询成功后再传给 `iswctype`。设备端虽然用整数表示标识，调用方仍应按分类名查询，避免依赖具体数值。

## 调用示例

单核调用时，`out` 至少容纳 4 个 `int`。wctype_t 保存分类名称对应的标识。以 digit 得到的标识检查宽字符，'9' 是最后一个十进制数字，紧邻的 ':' 是标点。未知名称返回零，应先检查再应用。预期写入 `[1, 1, 0, 1]`。

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_wctype_t(__gm__ int* out)
{
    const char digit[] = {'d', 'i', 'g', 'i', 't', '\0'};
    s::wctype_t category = s::wctype(digit);
    out[0] = category != 0;
    out[1] = s::iswctype(L'9', category) != 0;
    out[2] = s::iswctype(L':', category) != 0;
    const char missing[] = {'?', '\0'};
    out[3] = s::wctype(missing) == 0;
}
```


## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
