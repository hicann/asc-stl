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

用一个 AI Core 执行，out 指向可写三个 int 的全局内存。`p` 是指向 const int 的指针，用 NULL 初始化时与 nullptr 相等；指向局部整数后与 NULL 比较为假，再次置空则为真。预期依次写入 `[1, 0, 1]`。

```cpp
#include <asc/std/cstddef>

extern "C" __global__ __vector__ void example_cstddef_null(__gm__ int* out)
{
    const int value = 9;
    const int* p = NULL;
    out[0] = p == nullptr;
    p = &value;
    out[1] = p == NULL;
    p = NULL;
    out[2] = p == nullptr;
}
```

## 关联API

- [空指针类型 nullptr_t](nullptr_t.md)
- [本头文件的接口列表](asc_std_cstddef.md)
