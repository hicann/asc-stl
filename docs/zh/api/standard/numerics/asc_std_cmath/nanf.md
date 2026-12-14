# asc::std::nanf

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

`asc::std::nanf`构造静默NaN值；Device侧适用范围以本页float与执行位置约束为准。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自C++17起提供。执行位置限定按下列原型分别说明；执行位置宏已省略。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] float nanf(const char* tag) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `tag` | 输入 | 生成静默NaN所用的负载标记（以空字符结尾的字符串）；其内容映射到返回NaN的尾数位，空串表示无特定负载。 |

## 返回值说明

返回类型按各原型确定（`float`）。返回float类型的安静NaN。

## 约束说明

- 在 SIMT 中，`tag` 必须指向以空字符结尾的字符串，可在运行时传入。十进制、前缀为 `0` 的八进制以及前缀为 `0x` 或 `0X` 的十六进制取值的低 22 位作为负载。空标记或含非法字符的标记使用零负载。

## 调用示例

### SIMT 编程：标记不可用的归一化结果

每个 SIMT 线程处理一项记录。 输入示例 [0, 2, 4]，输出约为 [1, 0, 0]。

```cpp
#include <asc/std/cmath>

__global__ void calculate_nanf(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    const T normalized = x == T(0) ? asc::std::nanf("") : T(1) / x;
    output[i] = static_cast<T>(asc::std::isnan(normalized));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
