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

### SIMT · 保留宽字符结束标记

负值代表记录末尾，其他输入表示宽字符值。先存入 wint_t 并判定 WEOF，再编码为 0（结束）、1（ASCII）、2（其他）。每线程处理一条记录，输入 `[-1,0,65,946]` 时输出 `[0,1,1,2]`。

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void read_padded_labels(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::wint_t unit = input[i] < 0 ? WEOF : static_cast<asc::std::wint_t>(input[i]);
    output[i] = unit == WEOF ? 0 : (unit <= 127 ? 1 : 2);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
- [同名接口在 cwchar 中的用法](../asc_std_cwchar/wint_t.md)
