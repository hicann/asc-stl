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

使用一个 AI Core。`out` 指向全局内存，可写入 8 个 `int`。前两项用 bool 判断条件，将真、假分别写为 1、0。整数 5 和 3 不相等，对它们逐位求与、或、异或得到 1、7、6。取反后仅保留低三位得到 2。最后三次复合赋值将 mask 依次从 5 改为 1、5、4。预期写入 `[1, 0, 1, 1, 7, 6, 2, 4]`。

```cpp
#include <asc/std/ciso646>

extern "C" __global__ __vector__ void example_ciso646_asc_std_ciso646(__gm__ int* out)
{
    const bool ready = true;
    const bool empty = false;
    out[0] = ready and not empty;
    out[1] = empty or not ready;
    const unsigned a = 5u;
    const unsigned b = 3u;
    out[2] = a not_eq b;
    out[3] = static_cast<int>(a bitand b);
    out[4] = static_cast<int>(a bitor b);
    out[5] = static_cast<int>(a xor b);
    out[6] = static_cast<int>((compl a) bitand 7u);
    unsigned mask = a;
    mask and_eq b;
    mask or_eq 4u;
    mask xor_eq 1u;
    out[7] = static_cast<int>(mask);
}
```

## 关联API

[语言支持头文件](../language_support.md)
