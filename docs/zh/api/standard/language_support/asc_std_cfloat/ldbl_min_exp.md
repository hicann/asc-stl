# LDBL_MIN_EXP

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

头文件为 `<asc/std/cfloat>`。

`LDBL_MIN_EXP` 给出 `long double` 最小正规数的基数指数加一。基数为 2 时，最小正正规值为 2 的 (LDBL_MIN_EXP − 1) 次方。 本例只读取目标格式参数，无需在设备上执行该类型的运行时算术。

## 声明

直接使用 `LDBL_MIN_EXP`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

这里的数值取决于目标浮点格式。

## 调用示例

### SIMT 编程：检查缩放倍率的正规指数下界

每条通道描述符用整数 e 编码缩放倍率 2 的 e 次幂。每个线程生成一个下界筛选掩码，1 表示指数至少达到正规数的下界。LDBL_MIN_EXP 采用尾数在 [0.5, 1) 的指数约定，纯二次幂的边界为宏值减一。 在本次 950PR 配置下，输入 `[-1023, -1022, -1021]` 得到 `[0, 1, 1]`。

```cpp
#include <asc/std/cfloat>

__global__ void check_ldbl_min_exp(const int* scale_exponent, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    result[i] = scale_exponent[i] >= LDBL_MIN_EXP - 1;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
