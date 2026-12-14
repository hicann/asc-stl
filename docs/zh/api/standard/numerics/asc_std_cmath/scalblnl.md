# asc::std::scalblnl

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

头文件路径为：`<asc/std/cmath>`。

`asc::std::scalblnl`由`<asc/std/cmath>`提供，宿主long double同scalbn而long指数，后缀l别名

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自C++17起提供。执行位置限定按下列原型分别说明；执行位置宏已省略。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double scalblnl(long double value, long exponent) noexcept;
}
```

可用位置：Host。long double相关重载要求Host启用该类型支持。

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按FLT_RADIX（为2）的整数次幂缩放的浮点值（无量纲）。 |
| `exponent` | 输入 | 以2（FLT_RADIX）为底的整数指数（long，无量纲），结果为value * 2^exponent。 |

## 返回值说明

返回类型按各原型确定（`long double`）。返回输入乘以浮点基数的exponent次幂，指数以long传入。

## 约束说明

- 宿主long double同scalbn而long指数，后缀l别名。

## 调用示例

### Host 编程：从通道尾数重建增益

Host 侧为算子生成参考输出。 输入示例 [-1, 0, 2.5]，输出约为 [-4, 0, 10]。

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_scalblnl(const long double* input, long double* output, unsigned count)
{
    using T = long double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        output[i] = static_cast<T>(asc::std::scalblnl(x,2L));
    }
}

bool verify_example()
{
    using T = long double;
    const T input[] = {T(-1), T(0), T(2.5)};
    const T expected[] = {T(-4), T(0), T(10)};
    T output[3];
    calculate_scalblnl(input, output, 3);
    for (unsigned i = 0; i < 3; ++i) {
        if (!(asc::std::abs(output[i] - expected[i]) <= T(1e-6))) {
            return false;
        }
    }
    return true;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
