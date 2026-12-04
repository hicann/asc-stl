# PRIuMAX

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

头文件为 `<asc/std/cinttypes>`。

`PRIuMAX` 是 `printf` 输出 `uintmax_t` 十进制数时使用的格式片段。在 950PR 上，将它与 `"%"` 拼接即可得到 `%lu`。

## 声明

未预定义该宏时，头文件在目标 LP64 配置中给出以下回退值。

```cpp
#ifndef PRIuMAX
#define PRIuMAX "lu"
#endif
```


## 约束说明

在 950PR 的 Host、SIMD 和 SIMT 配置下，`asc::std::uintmax_t` 的实际类型都是 `unsigned long`（8 字节）。因此，头文件提供的格式片段是 `"lu"`，调用方在它前面加 `"%"` 即可得到 `%lu`。若先包含的系统头文件已经定义了 `PRIuMAX`，本头文件保留原定义。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。宏没有参数，展开成与 uintmax_t 配套的格式片段。950PR 上与百分号拼接得到 %lu，共三个可见字符。Kernel 检查字符串本身。预期写入 `[3, 1]`。

```cpp
#include <asc/std/cinttypes>

namespace {
constexpr char format_text[] = "%" PRIuMAX;
constexpr int length = sizeof(format_text) - 1;
constexpr bool matches = format_text[0] == '%' && format_text[1] == 'l' && format_text[2] == 'u';
}

extern "C" __global__ __vector__ void example_cinttypes_priumax(__gm__ int* out)
{
    out[0] = length;
    out[1] = matches;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cinttypes.md)
