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

`<asc/std/cstring>` 在当前工具链上通过包含的头文件引入 `NULL`。它是一个空指针常量，可用于初始化指针、将指针置空或判断指针是否为空。

## 声明

`NULL` 是不接收参数的宏，直接按 `NULL` 使用。宏展开形式由平台决定，例如可使用整数字面量零或 `nullptr`。

## 约束说明

在指针上下文中使用该宏。重载同时接受整数和指针时，整型形式的 `NULL` 会影响重载选择；需要明确表达空指针类型时使用 C++ 关键字 `nullptr`。空指针不能解引用。

## 调用示例

### SIMT 编程：处理可选的零点修正

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。`zero_point` 是可选的只读设备指针。传 `NULL` 时修正值取零；否则它指向一个所有线程共享的 `int`。输入和结果各有 `count` 项，加法结果须能用 `int` 表示。样本 `[2,8,-3]`、修正值 7 得到 `[9,15,4]`，传空指针则输出原样本。

```cpp
#include <asc/std/cstring>

__global__ void optional_zero_points(const int* samples, int* corrected, unsigned count, const int* zero_point)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int adjustment = zero_point == NULL ? 0 : *zero_point;
    corrected[i] = samples[i] + adjustment;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
