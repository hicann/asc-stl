# __bool_true_false_are_defined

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

头文件为 `<asc/std/cstdbool>`。

`__bool_true_false_are_defined` 是 C++17 的兼容宏。`bool` 是布尔类型。它的两个值是 `true` 和 `false`，转换为 `int` 后分别为 1 和 0。这些语言特性在 C++17 和 C++20 下均可直接使用。

## 声明

C++17 下，首次定义为整数常量 1。直接写宏名，无需括号。

```cpp
#define __bool_true_false_are_defined 1
```

## 约束说明

C++20 下仍可包含该头文件，但头文件不会新增此宏。如果包含前已经定义了该宏，两种模式都会保留原值。

## 调用示例

`out` 指向可写 3 个 `int` 的全局内存。第一个输出读取兼容宏，缺少该宏时写入 0。后两个输出将 bool 值 true 和它的逻辑非转换为 int，分别得到 1 和 0。若包含头文件前没有定义此宏，C++20 预期写入 `[0, 1, 0]`；C++17 预期写入 `[1, 1, 0]`。

```cpp
#include <asc/std/cstdbool>

extern "C" __global__ __vector__ void example_cstdbool_bool_true_false_are_defined(__gm__ int* out)
{
#if defined(__bool_true_false_are_defined)
    out[0] = __bool_true_false_are_defined;
#else
    out[0] = 0;
#endif
    const bool enabled = true;
    out[1] = static_cast<int>(enabled);
    out[2] = static_cast<int>(!enabled);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdbool.md)
