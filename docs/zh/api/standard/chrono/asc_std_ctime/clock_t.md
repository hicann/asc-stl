# asc::std::clock_t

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

`asc::std::clock_t`是clock()返回的处理器时钟计数类型；Host沿用平台time.h，Device使用long long。

标准语义参考：[cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime)。

## 声明

Host使用系统`<time.h>`的同名类型；Device使用`long long`。

```cpp
namespace asc::std {
// Host
using ::clock_t;
}
```

Device对应的类型声明为：

```cpp
namespace asc::std {
using clock_t = long long;
}
```

## 约束说明

设备上该类型只保存 tick。比较前需确认读数来自同一计数器，换算时间前需确认其时基。

## 调用示例

`out` 指向可容纳 2 个 `int` 的全局内存。设备上的 clock_t 是 long long。两个给定计数 80 和 95 相差 15 个 tick。只有确定所用计数器的时基后才能将差值换算为时间。预期写入 `[1, 15]`。

```cpp
#include <asc/std/ctime>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_clock_t(__gm__ int* out)
{
    const s::clock_t start = 80;
    const s::clock_t finish = 95;
    out[0] = s::is_same_v<s::clock_t, long long>;
    out[1] = static_cast<int>(finish - start);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
