# asc::std::isgreaterequal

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

`asc::std::isgreaterequal`按名称指定的浮点比较关系判断输入值，并遵守NaN的无序规则。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自C++17起提供。执行位置限定按下列原型分别说明；执行位置宏已省略。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] bool isgreaterequal(float x, float y) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。

### 原型2

```cpp
namespace asc::std {
template <class X, class Y, enable_if_t<__is_extended_arithmetic_v<X> && __is_extended_arithmetic_v<Y>, int> = 0>
[[nodiscard]] bool isgreaterequal(X x, Y y) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。`long double` 仅适用于 Host。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `X` | 左操作数的算术类型。 |
| `Y` | 右操作数的算术类型，可以与 `X` 不同。 |

未命名的默认模板参数用于重载选择，调用方无需提供。

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `x` | 输入 | 左操作数。 |
| `y` | 输入 | 右操作数。 |

## 返回值说明

返回类型按各原型确定（`bool`）。两个输入有序且x >= y时返回true。

## 约束说明

- 两个 `float` 仍使用原型1。原型2按共同浮点精度比较，整数按 `double` 参与类型提升。若有 `long double` 输入，Host 按相应的宽精度比较。
- 纯 SIMT 可比较 `float`、`double` 和不超过64位的整数。可用的低精度浮点类型先转换为 `float`。整数转换按最邻近舍入，正好居中时取偶数。
- 正零和负零相等。

## 调用示例

### SIMT 编程：检查闭区间下界

每个 SIMT 线程处理一项记录。 输入示例 [-1, 2, NaN]，对应第二输入 [−1, 2, 1]，输出约为 [1, 1, 0]。

```cpp
#include <asc/std/cmath>

__global__ void calculate_isgreaterequal(const float* input, const float* reference, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    const T y = reference[i];
    output[i] = static_cast<T>(asc::std::isgreaterequal(x,y));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
