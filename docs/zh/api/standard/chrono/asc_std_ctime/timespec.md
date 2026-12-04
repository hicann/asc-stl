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

`out` 指向可容纳 3 个 `int` 的全局内存。设备结构的 tv_sec 类型是 time_t，tv_nsec 类型是 long。示例从 2 秒加 999999999 纳秒的位置前进 1 纳秒，按规范化表示写成 3 秒、0 纳秒。结构不会自动处理进位。预期写入 `[2, 999999999, 3]`。

```cpp
#include <asc/std/ctime>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_timespec(__gm__ int* out)
{
    s::timespec stamp{2, 999999999L};
    out[0] = static_cast<int>(stamp.tv_sec);
    out[1] = static_cast<int>(stamp.tv_nsec);
    stamp.tv_sec += 1;
    stamp.tv_nsec = 0;
    out[2] = static_cast<int>(stamp.tv_sec);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
