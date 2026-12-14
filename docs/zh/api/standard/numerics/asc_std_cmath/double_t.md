# asc::std::double_t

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

`asc::std::double_t`标识浮点表达式的求值类型，不扩张本期Device数学函数精度。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 声明

```cpp
namespace asc::std {
using double_t = double;
} // namespace asc::std
```

## 约束说明

- 提供float函数重载、求值类型别名、比较函数、nanf和分类宏。

## 调用示例

### SIMT 编程：验证导入系数的符号

每个 SIMT 线程处理一项记录。 输入示例 [-1, -0, 3]，输出约为 [1, 1, 0]。 此例把输入的符号编码转成 binary64，检查传输中负零的符号。

```cpp
#include <asc/std/cmath>
#include <asc/std/bit>

__global__ void calculate_double_t(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    const auto bits = static_cast<unsigned long long>(asc::std::bit_cast<unsigned>(x) >> 31) << 63;
    output[i] = static_cast<T>(asc::std::signbit(asc::std::bit_cast<asc::std::double_t>(bits)));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
