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

### SIMT · 按本地 tick 预算标记任务

每个输入是同一设备计数器上已测得的非负 tick 差值。把它转换为 `clock_t`，在 tick 单位下与 8 比较。输入 `[0,8,9]` 得到 `[0,0,1]`。

```cpp
#include <asc/std/ctime>
#include <asc/std/cstddef>

__global__ void mark_slow_groups(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::clock_t elapsed = input[i];
    constexpr asc::std::clock_t budget = 8;
    output[i] = elapsed > budget;
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
