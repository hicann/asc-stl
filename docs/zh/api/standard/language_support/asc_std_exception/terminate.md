# asc::std::terminate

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

头文件路径为：`<asc/std/exception>`。

`asc::std::terminate`终止当前执行且不会返回。Host 调用当前安装的终止处理函数。Kernel 调用时会触发设备故障。

标准语义参考：[cppreference `exception`](https://en.cppreference.com/w/cpp/header/exception)。

## 函数原型

```cpp
namespace asc::std {
[[noreturn]] void terminate() noexcept;
} // namespace asc::std
```

## 参数说明

无参数。

## 返回值说明

返回类型为 `void`。一旦进入此函数，控制流就停在终止路径，调用者后面的语句不会执行。

## 约束说明

- `[[noreturn]]` 表示调用者无法继续执行；`noexcept` 表示此函数不会向调用者抛出 C++ 异常。
- AI Core SIMD和AI Core SIMT编程中终止当前设备执行。设备故障的具体状态码不属于接口保证。

## 调用示例

单核调用时，`out` 至少容纳 1 个 `int`。调用方把一个 int 类型的就绪标志预先写入 out[0]。任意非零值表示数据已就绪，Kernel 会把该位置改写为 1。若输入为 0，则调用无参数的 terminate() 结束设备执行，后面的赋值不会发生。零输入的分支不会正常返回。对于非零输入，预期写入 `[1]`。

```cpp
#include <asc/std/exception>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_exception_terminate(__gm__ int* out)
{
    static_assert(noexcept(s::terminate()));
    if (out[0] == 0) {
        s::terminate();
    }
    out[0] = 1;
}
```

## 关联API

- [本头文件的接口列表](asc_std_exception.md)
