# assert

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

头文件为 `<asc/std/cassert>`。

`assert(expression)` 检查一个可作为布尔条件使用的表达式。启用断言后，条件为真时继续执行。条件为假时，Host 按系统 `<assert.h>` 的规定报告断言失败并中止进程，设备上则停止当前 Kernel。

## 声明

这个宏接收一个条件表达式，结果类型为 `void`。调用形式如下。

```cpp
assert(expression)
```

## 约束说明

每次包含 `<asc/std/cassert>` 时，宏定义都取决于当时是否已定义 `NDEBUG`。调整 `NDEBUG` 后重新包含此头文件，后续的 `assert` 调用就会采用新设置。启用断言时，条件只求值一次。定义 `NDEBUG` 时，条件完全跳过。把正常计算所需的赋值和函数调用放在断言外；如果条件中含有顶层逗号，用括号将整个条件括起。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。NDEBUG 未定义时，第一个表达式将 evaluations 增到 1 且条件为真；定义 NDEBUG 后它不求值，计数仍为 0。按编译模式检查计数，两种配置都先写入 1。第二个断言的条件成立，12 除以 4 得到 3。此计数仅用于观察求值次数。预期写入 `[1, 3]`。

```cpp
#include <asc/std/cassert>

extern "C" __global__ __vector__ void example_cassert_assert(__gm__ int* out)
{
    int evaluations = 0;
    assert(++evaluations == 1);
    #if defined(NDEBUG)
    out[0] = evaluations == 0;
    #else
    out[0] = evaluations == 1;
    #endif
    const int samples = 4;
    assert(samples > 0);
    out[1] = 12 / samples;
}
```


## 关联API

- [本头文件的接口列表](asc_std_cassert.md)
