# asc::std::wctrans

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

`asc::std::wctrans` 将小写映射名查为转换描述符，再传给 towctrans。

标准语义参考：[cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype)。

## 函数原型

```cpp
namespace asc::std {
wctrans_t wctrans(const char* property) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `property` | 输入 | 指向以空字符结尾的名称字符串，例如 `"toupper"`。将返回的标识传给 `towctrans`。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `wctrans_t` | 名称受当前区域设置支持时返回对应描述符；未知名称返回0。 |

## 约束说明

用以空字符结尾的窄字符串传入转换名。设备按大小写匹配 `tolower` 和 `toupper`。其他名称返回 0。Host 按当前 C 区域设置查询。

## 调用示例

### SIMT · 按列选择大小写转换

字段由策略和码元组成，0 为转小写，1 为转大写，其余值保留输入。每线程处理一条记录，输入 `[0,65,1,98,2,99]` 时输出 `[97,66,99]`。

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void choose_wide_case(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int mode = input[2 * i];
    const char* name = mode == 0 ? "tolower" : (mode == 1 ? "toupper" : "missing");
    const auto transform = asc::std::wctrans(name);
    const auto unit = static_cast<asc::std::wint_t>(input[2 * i + 1]);
    output[i] = static_cast<int>(transform ? asc::std::towctrans(unit, transform) : unit);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
