# asc::std::imaxabs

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

头文件为 `<asc/std/cinttypes>`。

`asc::std::imaxabs` 接收一个 `intmax_t` 整数，返回同一类型的绝对值。

## 函数原型

```cpp
namespace asc::std {
constexpr intmax_t imaxabs(intmax_t value) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | `intmax_t` 类型的有符号整数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `intmax_t` | 返回对应宽度有符号整数的绝对值。 |

## 约束说明

输入的数学绝对值必须能用 intmax_t 表示。对 950PR 上的最小负数，调用前需排除或单独处理。函数没有溢出状态返回值。

## 调用示例

`out` 指向全局内存，可写入 4 个 `int`。负数 −17、零和正数 17 的绝对值分别是 17、0、17。最大正数的相反数仍然可安全取绝对值。这台设备上再小 1 的最小负数没有可表示的绝对值，示例不传入该值。预期写入 `[17, 0, 17, 1]`。

```cpp
#include <asc/std/cinttypes>
#include <asc/std/limits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cinttypes_imaxabs(__gm__ int* out)
{
    using T = s::intmax_t;
    constexpr T highest = s::numeric_limits<T>::max();
    out[0] = static_cast<int>(s::imaxabs(T{-17}));
    out[1] = static_cast<int>(s::imaxabs(T{0}));
    out[2] = static_cast<int>(s::imaxabs(T{17}));
    out[3] = s::imaxabs(-highest) == highest;
}
```


## 关联API

- [本头文件的接口列表](asc_std_cinttypes.md)
