# asc::std::clock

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

`asc::std::clock`在 Host 上读取进程使用的处理器时间，在设备上读取当前执行单元的计数器。

标准语义参考：[cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime)。

## 函数原型

```cpp
namespace asc::std {
clock_t clock() noexcept;
} // namespace asc::std
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `clock_t` | 在 Host 上读取进程使用的处理器时间，在设备上读取当前执行单元的计数器。 |

## 约束说明

SIMD Kernel 读取 get_sys_cnt，SIMT Kernel 读取 clock64。比较同一计数器的读数，考虑回绕；换算为秒要依据目标计数器的时基。

Host 转发到系统 ::clock()，返回进程消耗的处理器时间；系统无法提供该值时可返回 clock_t(-1)。

## 调用示例

`out` 指向可容纳 1 个 `int` 的全局内存。连续两次读取同一执行单元的本地计数。示例在计数器未回绕的两次读取间检查次序，允许两个读数相同。读数是 tick，不能用来获取当前日期。预期写入 `[1]`。

```cpp
#include <asc/std/ctime>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_clock(__gm__ int* out)
{
    const s::clock_t begin = s::clock();
    const s::clock_t end = s::clock();
    out[0] = end >= begin;
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
