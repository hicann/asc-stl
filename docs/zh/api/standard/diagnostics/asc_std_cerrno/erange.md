# ERANGE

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

包含 `<asc/std/cerrno>` 后，Kernel 可以用错误码 `ERANGE` 报告以下情况：数值超出了结果类型可表示的范围。

## 声明

设备编译时，头文件提供如下固定值。Host 从平台 C 库取得同名宏。

```cpp
#define ERANGE 34
```

## 约束说明

设备将 `ERANGE` 定义为正的 int 常量 34。如果编译前已将该宏定义为其他值，此头会报编译错误。Kernel 可把该常量写入调用方的状态槽；读取宏本身不会产生错误或改变状态。Host 上按平台的 `<cerrno>` 解释错误码。

## 调用示例

### SIMT 编程 · 将像素值压入 8 位输出

输入包含 `count` 个 `int` 像素值。为输出分配 `count` 个 `unsigned char`，为每个像素分配一个 `int` 状态槽。使用至少 `count` 个一维线程。每个线程调用 `asc::std::clamp` 将一个值限制到 `[0, 255]`，发生截断时记录 `ERANGE`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cerrno>
#include <asc/std/cstddef>

__global__ void pack_u8(const int* input, unsigned char* output, int* status, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int x = input[i];
    const int clipped = asc::std::clamp(x, 0, 255);
    output[i] = static_cast<unsigned char>(clipped);
    status[i] = x == clipped ? 0 : ERANGE;
}
```

输入 `[-1, 0, 255, 256]` 得到像素 `[0, 0, 255, 255]` 和状态 `[34, 0, 0, 34]`。上下界本身都可以精确表示。

## 关联API

- [本头文件的接口列表](asc_std_cerrno.md)
