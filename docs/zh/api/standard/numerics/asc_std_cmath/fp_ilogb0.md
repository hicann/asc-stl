# FP_ILOGB0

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

`FP_ILOGB0`是`asc::std::ilogb(0)`返回的标准失败值。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 声明

```cpp
#define FP_ILOGB0 (-2147483647 - 1)
```

## 约束说明

- 包含`<asc/std/cmath>`后始终定义。
- 宏值等于`(-2147483647 - 1)`。

## 调用示例

### SIMT 编程：为异常幅度记录指数状态

每个 SIMT 线程处理一项记录。 输入示例 [0, 0.5, 8]，输出约为 [-32, -1, 3]。

```cpp
#include <asc/std/cmath>

__global__ void calculate_fp_ilogb0(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    const bool exceptional = x == T(0);
    const int exponent_code = exceptional ? FP_ILOGB0 : asc::std::ilogb(x);
    output[i] = static_cast<T>(exponent_code == FP_ILOGB0 ? T(-32) : static_cast<T>(exponent_code));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
