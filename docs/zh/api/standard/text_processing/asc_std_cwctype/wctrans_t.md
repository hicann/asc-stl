# asc::std::wctrans_t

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

`asc::std::wctrans_t` 保存 wctrans 返回的宽字符转换描述符。

标准语义参考：[cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype)。

## 声明

Host 使用系统标准库定义的类型。

```cpp
namespace asc::std {
using wctrans_t = ::std::wctrans_t;
}
```

设备端使用 `unsigned int`。

```cpp
namespace asc::std {
using wctrans_t = unsigned int;
}
```

## 约束说明

保存同一环境中 `wctrans` 返回的标识，查询成功后再传给 `towctrans`。Host 使用系统库的类型，不能假定转换标识是整数。

## 调用示例

单核调用时，`out` 至少容纳 4 个 `int`。wctrans_t 用于保存可传给 towctrans 的转换标识。toupper 选择转大写，z 变成 Z，问号保持原值。未知名称返回零，应先检查再应用。预期写入 `[1, 1, 1, 1]`。

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_wctrans_t(__gm__ int* out)
{
    const char upper[] = {'t', 'o', 'u', 'p', 'p', 'e', 'r', '\0'};
    s::wctrans_t operation = s::wctrans(upper);
    out[0] = operation != 0;
    out[1] = s::towctrans(L'z', operation) == L'Z';
    out[2] = s::towctrans(L'?', operation) == L'?';
    const char missing[] = {'?', '\0'};
    out[3] = s::wctrans(missing) == 0;
}
```


## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
