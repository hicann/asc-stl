# TIME_UTC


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

全局宏 `TIME_UTC` 表示通用协调时间（UTC）的时间基准。Host 的 timespec_get 接受该值作为第二个参数。

## 声明

```cpp
#if (defined(__CCE__) || defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)) && !defined(TIME_UTC)
#define TIME_UTC 1
#endif
```

## 约束说明

Host 沿用系统 <time.h> 的定义。设备在宏尚未定义时将其设为 1。它是时间基准的标记，不能指示读取时刻。Kernel 可以接收带有基准标记的时间数据。

## 调用示例

### SIMT · 筛选带 UTC 基准的追踪记录

每项有基准标签和秒内纳秒数两个整数字段。只将 `TIME_UTC` 记录转换为毫秒，其他记录输出 -1。设备默认配置下 `TIME_UTC` 为 1，`[(1,250000000),(0,250000000)]` 得到 `[250,-1]`。

```cpp
#include <asc/std/ctime>
#include <asc/std/cstddef>

__global__ void decode_trace_time(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int base = input[2 * i];
    const int nanos = input[2 * i + 1];
    output[i] = base == TIME_UTC ? nanos / 1000000 : -1;
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
