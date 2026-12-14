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

### SIMT · 按字符类生成十六进制掩码

用 xdigit 描述符标记可以进入十六进制解码器的码元。每线程处理一条记录，输入 `[48,102,103,65318]` 时输出 `[1,1,0,0]`。

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void wide_hex_mask(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto hex = asc::std::wctype("xdigit");
    output[i] = asc::std::iswctype(input[i], hex) != 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
