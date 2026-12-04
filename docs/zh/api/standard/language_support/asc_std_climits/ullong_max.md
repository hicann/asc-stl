# ULLONG_MAX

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

头文件路径为：`<asc/std/climits>`。

`ULLONG_MAX` 给出 `unsigned long long` 可表示的最大整数值。

标准语义参考：[cppreference `climits`](https://en.cppreference.com/w/cpp/header/climits)。

## 声明

直接使用 `ULLONG_MAX`，不带括号。在 950PR 上，表达式的类型为 `unsigned long long`。

## 约束说明

转换到无符号类型时，结果按该类型的取值个数取模。把最大值加一再转回该类型会得到零。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。ULLONG_MAX 是 unsigned long long 的最大值。把 −1 转为该无符号类型得到同一值。把最大值加 1 再存回该类型，结果为 0，因此两个比较均写入 1。预期依次写入 `[1, 1]`。

```cpp
#include <asc/std/climits>

extern "C" __global__ __vector__ void example_ullong_max(__gm__ int* out)
{
    using T = unsigned long long;
    const T largest = ULLONG_MAX;
    out[0] = largest == static_cast<T>(-1);
    out[1] = static_cast<T>(largest + 1u) == 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
