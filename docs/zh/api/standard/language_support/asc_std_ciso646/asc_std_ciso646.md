# 头文件asc/std/ciso646

## 产品支持情况

本页的 Kernel 示例适用于 Ascend 950PR。

## 功能说明

C++17 和 C++20 均可包含此兼容头文件。下列 11 种运算符拼写是 C++ 语言的一部分，可以直接在 Kernel 中使用。

## 使用方式

```cpp
#include <asc/std/ciso646>
```

## 约束说明

逻辑运算 `and`、`or`、`not` 对应 `&&`、`||`、`!`。`not_eq` 对应 `!=`。位运算 `bitand`、`bitor`、`xor`、`compl` 对应 `&`、`|`、`^`、`~`；复合赋值 `and_eq`、`or_eq`、`xor_eq` 对应 `&=`、`|=`、`^=`。

## 调用示例

### SIMT · 筛选已就绪且有效的分块

每线程检查一条任务状态，位 0 表示就绪，位 1 表示取消。保留高位作为其他状态位。输入 `[0, 1, 3, 5]` 生成调度掩码 `[0, 1, 0, 1]`。一维网格覆盖 `count` 项，每个输出为一个整数。`bitand`、`and` 和 `not` 是 C++ 的运算符拼写。

```cpp
#include <asc/std/ciso646>
#include <asc/std/cstddef>

__global__ void select_ready_tiles(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned flags = static_cast<unsigned>(input[i]);
    const bool ready = (flags bitand 1u) not_eq 0;
    const bool cancelled = (flags bitand 2u) not_eq 0;
    output[i] = ready and not cancelled;
}
```

## 关联API

[语言支持头文件](../language_support.md)
