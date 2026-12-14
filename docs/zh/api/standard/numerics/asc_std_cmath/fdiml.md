# asc::std::fdiml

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

`asc::std::fdiml`由`<asc/std/cmath>`提供，宿主long double正差，后缀l别名

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自C++17起提供。执行位置限定按下列原型分别说明；执行位置宏已省略。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double fdiml(long double x, long double y) noexcept;
}
```

可用位置：Host。long double相关重载要求Host启用该类型支持。

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `x` | 输入 | 控制本次操作的标量值；有效取值由声明和约束说明共同确定。 |
| `y` | 输入 | 控制本次操作的标量值；有效取值由声明和约束说明共同确定。 |

## 返回值说明

返回类型按各原型确定（`long double`）。x大于y时返回x-y，否则返回正零。

## 约束说明

- 保持参数说明中的数学定义域及指针有效性要求；可用位置和语言条件按各原型分别确定。

## 调用示例

### Host 编程：度量功率超阈值的部分

Host 侧为算子生成参考输出。 输入示例 [0, 2, 5]，对应第二输入 [−1, 2, 1]，输出约为 [1, 0, 4]。

```cpp
#include <asc/std/cmath>
#include <limits>

void calculate_fdiml(const long double* input, const long double* reference, long double* output, unsigned count)
{
    using T = long double;
    for (unsigned i = 0; i < count; ++i) {
        const T x = input[i];
        const T y = reference[i];
        output[i] = static_cast<T>(asc::std::fdiml(x,y));
    }
}

bool verify_example()
{
    using T = long double;
    const T input[] = {T(0), T(2), T(5)};
    const T reference[] = {T(-1), T(2), T(1)};
    const T expected[] = {T(1), T(0), T(4)};
    T output[3];
    calculate_fdiml(input, reference, output, 3);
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
