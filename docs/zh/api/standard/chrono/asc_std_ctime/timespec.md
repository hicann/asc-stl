# asc::std::timespec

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

头文件路径为：`<asc/std/ctime>`。

`asc::std::timespec`以秒和纳秒字段保存时间值。

标准语义参考：[cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime)。

## 声明

以下为设备声明；Host 复用系统的 timespec。

```cpp
namespace asc::std {
struct timespec {
    time_t tv_sec;
    long tv_nsec;
};
} // namespace asc::std
```

## 约束说明

用 tv_sec 保存整秒数，tv_nsec 保存不足一秒的纳秒数。表示规范化时间时，tv_nsec 的范围为 0 至 999999999。

## 调用示例

### SIMT · 为采样时刻加上 250 毫秒

每个输入是同一秒内的毫秒，范围 0 至 999。线程为采样时刻加上 250 毫秒，规范化后输出秒和剩余毫秒。输入 `[0, 749, 750, 999]` 得到 `[10,250, 10,999, 11,0, 11,249]`。

```cpp
#include <asc/std/ctime>
#include <asc/std/cstddef>

__global__ void normalize_deadlines(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::timespec deadline{10, static_cast<long>(input[i]) * 1000000L};
    deadline.tv_nsec += 250000000L;
    if (deadline.tv_nsec >= 1000000000L) {
        ++deadline.tv_sec;
        deadline.tv_nsec -= 1000000000L;
    }
    output[2 * i] = static_cast<int>(deadline.tv_sec);
    output[2 * i + 1] = static_cast<int>(deadline.tv_nsec / 1000000L);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
