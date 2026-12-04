# __alignas_is_defined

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

头文件为 `<asc/std/cstdalign>`。

`__alignas_is_defined` 是 C++17 的兼容宏。`alignas(16)` 可以给类型指定 16 字节对齐，`alignof(T)` 可以读取类型 `T` 的对齐字节数。这些语言特性在 C++17 和 C++20 下均可直接使用。

## 声明

C++17 下，首次定义为整数常量 1。直接写宏名，无需括号。

```cpp
#define __alignas_is_defined 1
```

## 约束说明

C++20 下仍可包含该头文件，但头文件不会新增此宏。如果包含前已经定义了该宏，两种模式都会保留原值。

## 调用示例

`out` 指向可写 2 个 `int` 的全局内存。第一个输出读取兼容宏，缺少该宏时写入 0。第二个输出使用 alignof 读取以 alignas(16) 声明的 Record 的对齐字节数。若包含头文件前没有定义此宏，C++20 预期写入 `[0, 16]`；C++17 预期写入 `[1, 16]`。

```cpp
#include <asc/std/cstdalign>

extern "C" __global__ __vector__ void example_cstdalign_alignas_is_defined(__gm__ int* out)
{
#if defined(__alignas_is_defined)
    out[0] = __alignas_is_defined;
#else
    out[0] = 0;
#endif
    struct alignas(16) Record { int field; };
    out[1] = alignof(Record);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdalign.md)
