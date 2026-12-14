# asc::std::acos（函数模板）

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

`asc::std::acos`的Host整型兼容重载将整数提升为double后计算反余弦，并返回double，与标准`<cmath>`整型调用的行为一致。设备侧整型实参仍经float重载计算并返回float。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自C++17起提供。执行位置限定按下列原型分别说明；执行位置宏已省略。

### 原型1

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
[[nodiscard]] constexpr double acos(Tp value) noexcept;
}
```

可用位置：Host。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Tp` | 数值类型；须满足对应原型中的整数、浮点或混合算术选择条件。 |

未命名的默认int模板形参用于重载选择，调用方无需提供。

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 整型输入；有效实数定义域内的整数为 -1、0和1。 |

## 返回值说明

返回类型按各原型确定（`double`）。返回反余弦；实数结果位于[0, π]，单位为弧度。

## 约束说明

- 仅可在Host调用。
- Integer必须是整数类型（含bool）。
- 整型实参提升为double后计算并返回double，对齐标准`<cmath>`行为。

## 调用示例

### Host 编程：从方向余弦恢复夹角

Host 侧为算子生成参考输出。 输入示例 [-1, 0, 1]，输出约为 [3.1416, 1.5708, 0]。

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_acos_function_template(const double* input, double* output, unsigned count)
{
    using T = double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        output[i] = static_cast<T>(asc::std::acos(static_cast<int>(x)));
    }
}

bool verify_example()
{
    using T = double;
    const T input[] = {T(-1), T(0), T(1)};
    const T expected[] = {T(3.1415926535898), T(1.5707963267949), T(0)};
    T output[3];
    calculate_acos_function_template(input, output, 3);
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
