# EDOM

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

包含 `<asc/std/cerrno>` 后，Kernel 可以用错误码 `EDOM` 报告以下情况：参数超出了函数的定义域，例如对负数取实数平方根。

## 声明

设备编译时，头文件提供如下固定值。Host 从平台 C 库取得同名宏。

```cpp
#define EDOM 33
```

## 约束说明

设备将 `EDOM` 定义为正的 int 常量 33。如果编译前已将该宏定义为其他值，此头会报编译错误。Kernel 可把该常量写入调用方的状态槽；读取宏本身不会产生错误或改变状态。Host 上按平台的 `<cerrno>` 解释错误码。

## 调用示例

### SIMT 编程 · 对有限实数逐元素开方

输入 `input` 是 `count` 个有限 `float`，`output` 和 `status` 分别提供相同长度的结果和错误码缓冲区。使用至少 `count` 个一维线程，每个线程处理一个元素。负数对应的结果填 0 并显式写入 `EDOM`。

```cpp
#include <asc/std/cerrno>
#include <asc/std/cstddef>
#include "simt_api/asc_simt.h"

__global__ void sqrt_with_status(const float* input, float* output, int* status, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const float x = input[i];
    if (x < 0.0f) {
        output[i] = 0.0f;
        status[i] = EDOM;
        return;
    }
    output[i] = sqrtf(x);
    status[i] = 0;
}
```

输入 `[4, 0, -1]` 得到结果 `[2, 0, 0]` 和状态 `[0, 0, 33]`。后两个结果同为 0，状态码区分了合法零值和定义域错误。

## 关联API

- [本头文件的接口列表](asc_std_cerrno.md)
