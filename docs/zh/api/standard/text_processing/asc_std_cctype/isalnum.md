# asc::std::isalnum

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

头文件路径为：`<asc/std/cctype>`。

`asc::std::isalnum`判断输入是否为字母或十进制数字；属于该类时返回非零值，否则返回 0。

标准语义参考：[cppreference `cctype`](https://en.cppreference.com/w/cpp/header/cctype)。

## 函数原型

```cpp
namespace asc::std {
int isalnum(int value) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 传入一个 `int`，其值为字节的无符号编码或输入结束标记 `EOF`。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `int` | 在设备上匹配 十进制数字或大小写英文字母 时返回非零值，其他值（包括 EOF）返回 0。 |

## 约束说明

传入 int 值。跨环境可用的输入是 EOF 或可用 unsigned char 表示的值。若输入来自可能带符号的 char，先转成 unsigned char，再提升为 int；由读入函数返回的 EOF 应原样传递。设备使用固定 C 规则；Host 委托给标准库并遵循它的字符分类规则。

## 调用示例

### SIMT 编程 · 检查四字节特征键

特征表要求键由四个 ASCII 字母或数字组成。一个线程检查一个完整键，遇到第一个不合格字节便结束。使用一维网格覆盖 `count` 项。输入有 `4 × count` 个字节，独立的输出缓冲区有 `count` 个字节。

```cpp
#include <asc/std/cctype>
#include <asc/std/cstddef>

__global__ void valid_feature_keys(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    for (unsigned j = 0; j < 4; ++j) {
        if (!asc::std::isalnum(input[4 * i + j])) {
            output[i] = 0;
            return;
        }
    }
    output[i] = 1;
}
```

`A9z0`、`x_73`、`0012` → `[1, 0, 1]`。

## 关联API

- [本头文件的接口列表](asc_std_cctype.md)
