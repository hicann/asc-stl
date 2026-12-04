# asc::std::llabs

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

包含 `<asc/std/cstdlib>`。 `asc::std::llabs` 接收一个 `long long` 整数，返回同一类型的绝对值。

## 函数原型

```cpp
namespace asc::std {
constexpr long long llabs(long long value) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待取绝对值的有符号整数值，类型为long long；为最小负值时结果无有效表示。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `long long` | 返回对应宽度有符号整数的绝对值。 |

## 约束说明

调用前排除 `long long` 的最小负数，因为其绝对值超出了 `long long` 的最大值。

## 调用示例

`out` 指向全局内存，可写入 5 个 `int`。llabs 接收并返回 long long。负数取反，零与正数保持原值；只应传入绝对值可由 long long 表示的输入。最后两项示范同一头文件导出的 float 和 double 版 abs。double 比较在编译期完成。预期写入 `[7, 0, 7, 1, 1]`。

```cpp
#include <asc/std/cstdlib>

namespace s = asc::std;

constexpr bool double_case = s::abs(-2.5) == 2.5;

extern "C" __global__ __vector__ void example_cstdlib_llabs(__gm__ int* out)
{
    out[0] = static_cast<int>(s::llabs(-7LL));
    out[1] = static_cast<int>(s::llabs(0LL));
    out[2] = static_cast<int>(s::llabs(7LL));
    out[3] = s::abs(-2.5f) == 2.5f;
    out[4] = double_case;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdlib.md)
