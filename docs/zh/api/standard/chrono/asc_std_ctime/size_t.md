# asc::std::size_t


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

包含 <asc/std/ctime> 即可使用 size_t 表示对象占用的字节数，其类型与 sizeof 返回的无符号整数类型一致。

## 声明

```cpp
namespace asc::std {
#if defined(__CCE__) || defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
using size_t = __SIZE_TYPE__;
#else
using ::size_t;
#endif
}
```

## 约束说明

Host 导入系统 <time.h> 中的类型。设备采用编译器的大小类型。计算秒数及纳秒时使用 timespec 的对应字段类型。

## 调用示例

### SIMT · 从定长追踪窗口选取最后一个样本

每条记录有一个长度和三个预留的采样值，长度范围为 0 到 3。用 `size_t` 计算记录和尾元素偏移，空窗口输出 -1。`[2,5,8,0]` 与 `[0,0,0,0]` 得到 `[8,-1]`。

```cpp
#include <asc/std/ctime>
#include <asc/std/cstddef>

__global__ void gather_latest_tick(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::size_t base = 4 * i;
    const auto length = static_cast<asc::std::size_t>(input[base]);
    output[i] = length == 0 ? -1 : input[base + length];
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
