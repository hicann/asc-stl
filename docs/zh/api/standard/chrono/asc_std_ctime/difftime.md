# asc::std::difftime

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

`asc::std::difftime`计算两个时间值之间以秒为单位的差。

标准语义参考：[cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime)。

## 函数原型

```cpp
namespace asc::std {
constexpr double difftime(time_t end, time_t start) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `end` | 输入 | 结束时刻的日历时间（time_t，单位为秒）。 |
| `start` | 输入 | 起始时刻的日历时间（time_t，单位为秒）；返回end减start的秒数差。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `double` | `end - start` 的秒数。`end` 早于 `start` 时结果为负，两者相等时为零。 |

## 约束说明

两个参数均须使用同一时间原点和秒单位。函数只计算给定值之差，无需查询设备时钟。

实现先求两个整数秒数的差值大小，再转换为 double。因此两个很大的相邻秒数仍相差 1；若差值本身超过 double 的精确整数范围，结果可能经过舍入。

## 调用示例

`out` 指向可容纳 3 个 `int` 的全局内存。第一个 time_t 是终点，第二个是起点，单位均为秒。正序、反序和相同输入分别得到 double 值 2、−2、0。为在设备上核对结果，示例读取双精度数的 64 位表示。预期写入 `[1, 1, 1]`。

```cpp
#include <asc/std/ctime>
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_difftime(__gm__ int* out)
{
    const s::time_t start = 10;
    const s::time_t end = 12;
    out[0] = s::bit_cast<unsigned long long>(s::difftime(end, start)) == 0x4000000000000000ULL;
    out[1] = s::bit_cast<unsigned long long>(s::difftime(start, end)) == 0xc000000000000000ULL;
    out[2] = s::bit_cast<unsigned long long>(s::difftime(start, start)) == 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
