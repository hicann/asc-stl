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

### SIMT · 遇到流结束标记时停止计数

每条记录有三个有符号字段，-1 表示宽字符流结束。普通的零码元仍占一项。输出第一个结束标记前的有效项数。每线程处理一条记录，输入 `[65,0,-1,-1,65,66,65,66,67]` 时输出 `[2,0,3]`。

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void wide_field_length(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    int length = 0;
    while (length < 3) {
        const auto unit = static_cast<asc::std::wint_t>(input[3 * i + length]);
        if (unit == WEOF) {
            break;
        }
        ++length;
    }
    output[i] = length;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
- [同名接口在 cwchar 中的用法](../asc_std_cwchar/weof.md)
