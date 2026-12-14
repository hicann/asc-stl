# NULL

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

`<asc/std/cstddef>` 通过平台的 `<stddef.h>` 引入 `NULL`。它是一个空指针常量，可用于初始化指针、将指针置空或判断指针是否为空。

## 声明

`NULL` 是不接收参数的宏，直接按 `NULL` 使用。宏展开形式由平台决定，例如可使用整数字面量零或 `nullptr`。

## 约束说明

在指针上下文中使用该宏。重载同时接受整数和指针时，整型形式的 `NULL` 会影响重载选择；需要明确表达空指针类型时使用 C++ 关键字 `nullptr`。空指针不能解引用。

## 调用示例

### SIMT 编程：处理可选的偏置张量

一个线程处理一个元素。提供偏置时，`bias` 指向与输入等长的整数数组，结果为逐元素相加；传入空指针时，Kernel 用 `NULL` 检查后直接复制输入。输入 `[2, 5, 8]` 搭配偏置 `[1, −2, 3]` 得到 `[3, 3, 11]`，省略偏置时得到 `[2, 5, 8]`。输入与偏置之和须能以 `int` 表示。

按一维网格启动至少 `count` 个线程。输入有 `count` 个元素，输出有 `count` 个元素，两者使用独立缓冲区。

```cpp
#include <asc/std/cstddef>

__global__ void apply_optional_bias(const int* input, const int* bias, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = bias == NULL ? input[i] : input[i] + bias[i];
}
```

## 关联API

- [空指针类型 nullptr_t](nullptr_t.md)
- [本头文件的接口列表](asc_std_cstddef.md)
