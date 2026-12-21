# asc::std::modff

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

`asc::std::modff`把浮点值分解为整数部分和小数部分；Device侧适用范围以本页float与执行位置约束为准。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自C++17起提供。执行位置限定按下列原型分别说明；执行位置宏已省略。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] constexpr float modff(
    float value, float* integer_part) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。以下constexpr适用于Host；Device声明不带constexpr，调用在运行期执行。

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待拆分为整数部分与小数部分的输入值（无量纲）。 |
| `integer_part` | 输出 | 接收整数部分的有效同类型存储。 |

## 返回值说明

返回类型按各原型确定（`float`）。返回小数部分，并写入同符号的整数部分。

## 约束说明

- 输出指针须指向可写存储。开启 Host 断言时检查空指针。
- 提供float重载和标准 *f别名，底层能力由Ascend C开发套件提供。

## 调用示例

### SIMT 编程：提取插值的小数偏移

每个 SIMT 线程处理一项记录。 输入示例 [-1.25, 0.5, 2]，输出约为 [-0.25, 0.5, 0]。

```cpp
#include <asc/std/cmath>

__global__ void calculate_modff(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    T whole;
    output[i] = static_cast<T>(asc::std::modff(x,&whole));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
