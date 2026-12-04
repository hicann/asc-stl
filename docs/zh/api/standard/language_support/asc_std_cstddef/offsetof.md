# offsetof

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

头文件路径为：`<asc/std/cstddef>`。

`offsetof`计算给定成员相对于标准布局类型对象起始地址的字节偏移。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 声明

```cpp
#define offsetof(type, member) __builtin_offsetof(type, member)
```

## 约束说明

type 应为标准布局类型，member 为其非静态数据成员且不能是位域。结果为以字节计的 size_t 常量。优先采用系统头提供的宏。

## 调用示例

由一个 AI Core 将结果写入 `out`，输出缓冲区至少容纳 2 个 `int`。宏接收标准布局类型 Pair 和成员名。偏移按字节计，第一个 int 从 0 开始，第二个紧随第一个。预期依次写入 `[0, 1]`。

```cpp
#include <asc/std/cstddef>

extern "C" __global__ __vector__ void example_offsetof(__gm__ int* out)
{
    struct Pair { int first; int second; };
    out[0] = offsetof(Pair, first);
    out[1] = offsetof(Pair, second) == sizeof(int);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
