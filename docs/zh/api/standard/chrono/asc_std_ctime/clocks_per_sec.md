# CLOCKS_PER_SEC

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

`CLOCKS_PER_SEC`给出每秒对应的处理器时钟计数单位。

标准语义参考：[cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime)。

## 声明

Host直接使用`<time.h>`给出的平台定义，其值不得假定为1 GHz。

Device未预先定义该宏时，ASC-STL提供以下缺省定义：

```cpp
#define CLOCKS_PER_SEC 1000000000L
```

## 约束说明

设备头文件只在宏尚未定义时提供默认值。不同运行环境提供的值可能不同；要解释实际读数，还需确认所用设备计数器的时基。

## 调用示例

### Host · 将 Host 打包阶段的处理器时间换算为秒

在同一进程内读取两次处理器计数，校验工作量后用 `CLOCKS_PER_SEC` 换算秒。示例不将这个 Host 时基用于设备的硬件计数器。

```cpp
#include <asc/std/ctime>

bool measure_pack_cpu()
{
    const auto begin = asc::std::clock();
    volatile unsigned checksum = 0;
    for (unsigned i = 0; i < 64; ++i) {
        checksum = checksum + i;
    }
    const auto end = asc::std::clock();
    if (begin == static_cast<asc::std::clock_t>(-1) || end < begin) {
        return false;
    }
    const double seconds = static_cast<double>(end - begin) / CLOCKS_PER_SEC;
    return seconds >= 0.0 && checksum == 2016;
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
