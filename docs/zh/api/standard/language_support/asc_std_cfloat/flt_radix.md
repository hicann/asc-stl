# FLT_RADIX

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

`FLT_RADIX` 是浮点数有效数字和指数采用的基数。950PR 这里返回 2，表示浮点指数以 2 的幂缩放。

## 声明

直接使用 `FLT_RADIX`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

这里的数值取决于目标浮点格式。

## 调用示例

### SIMT 编程：核验量化倍率的基数

每个通道的描述符给出指数倍率使用的基数。筛选与目标浮点基数一致的通道，供后续直接按基数指数解码。 在本次 950PR 配置下，输入 `[1, 2, 10, 16]` 得到 `[0, 1, 0, 0]`。

```cpp
#include <asc/std/cfloat>

__global__ void check_flt_radix(const int* radices, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    result[i] = radices[i] == FLT_RADIX;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
