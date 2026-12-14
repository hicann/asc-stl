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

### SIMT · 在字典查找前规范化大小写

把有大小写之分的 ASCII 字母转为小写，使用设备支持的 tolower 转换。每线程处理一条记录，输入 `[65,90,48,946]` 时输出 `[97,122,48,946]`。

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void fold_wide_key(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto fold = asc::std::wctrans("tolower");
    output[i] = static_cast<int>(asc::std::towctrans(input[i], fold));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
