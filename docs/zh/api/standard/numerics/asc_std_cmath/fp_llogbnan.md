# FP_LLOGBNAN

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

`FP_LLOGBNAN`是兼容数值宏；当前头文件不提供llogb函数。

CANN 9.2.2 的 950PR 设备头未定义此宏。本例使用 Host 的 `<cmath>` 环境。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 声明

宏的具体整数值由数学实现定义。使用宏名判断对应的NaN指数结果，不依赖固定数值。

```cpp
#include <asc/std/cmath>

constexpr auto nan_exponent = FP_LLOGBNAN;
```

## 约束说明

- 该宏作为兼容数值常量提供；不能据此推断头文件还声明了llogb函数。

- 包含`<asc/std/cmath>`后始终定义。
- 宏值为LONG_MIN或LONG_MAX，由当前数学实现决定。

## 调用示例

### Host 编程：为异常幅度记录指数状态

Host 侧为算子生成参考输出。 输入示例 [NaN, 0.5, 8]，输出约为 [-32, -1, 3]。

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_fp_llogbnan(const float* input, float* output, unsigned count)
{
    using T = float;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        const bool exceptional = asc::std::isnan(x);
        const long exponent_code = exceptional ? FP_LLOGBNAN : asc::std::ilogb(x);
        output[i] = static_cast<T>(exponent_code == FP_LLOGBNAN ? T(-32) : static_cast<T>(exponent_code));
    }
}

bool verify_example()
{
    using T = float;
    const T input[] = {std::numeric_limits<T>::quiet_NaN(), T(0.5), T(8)};
    const T expected[] = {T(-32), T(-1), T(3)};
    T output[3];
    calculate_fp_llogbnan(input, output, 3);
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
