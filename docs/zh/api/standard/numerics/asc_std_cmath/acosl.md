# asc::std::acosl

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

`asc::std::acosl`在Host上以long double精度计算反余弦，结果以弧度表示，取值范围为[0, π]。long double的实际精度由Host平台和工具链决定，不保证高于double。

cmath 的 `l` 后缀宿主别名族（如 `sinl`、`fabsl`、`sqrtl` 等）当前均已交付：各别名与 `acosl` 一样仅限 Host 车道，经对应的 `__builtin_*l` 入口路由，本库不在设备车道暴露 long double。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自C++17起提供。执行位置限定按下列原型分别说明；执行位置宏已省略。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double acosl(long double value) noexcept;
}
```

可用位置：Host。long double相关重载要求Host启用该类型支持。

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待计算的long double值，有效定义域为[-1, 1]。 |

## 返回值说明

返回类型按各原型确定（`long double`）。返回反余弦；实数结果位于[0, π]，单位为弧度。

## 约束说明

- 仅可在Host调用。
- 使用参数对应的浮点精度。
- 有效实数输入范围为[-1, 1]。

## 调用示例

### Host 编程：从方向余弦恢复夹角

Host 侧为算子生成参考输出。 输入示例 [-1, 0, 1]，输出约为 [3.1416, 1.5708, 0]。

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_acosl(const long double* input, long double* output, unsigned count)
{
    using T = long double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        output[i] = static_cast<T>(asc::std::acosl(x));
    }
}

bool verify_example()
{
    using T = long double;
    const T input[] = {T(-1), T(0), T(1)};
    const T expected[] = {T(3.1415926535898), T(1.5707963267949), T(0)};
    T output[3];
    calculate_acosl(input, output, 3);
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
