# asc::std::latch::max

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

头文件为 `<asc/std/latch>`。

`asc::std::latch::max`返回该类型允许的最大值。

标准语义参考：[cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch)。

## 函数原型

所属类型：[`asc::std::latch`](latch.md)。

```cpp
static constexpr ptrdiff_t max() noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `ptrdiff_t` | 返回该类型允许的最大值。 |

## 约束说明

在 Host 或 AI Core SIMT 代码中直接调用静态成员 `max()` 即可，无需创建同步对象。

## 调用示例

### SIMT 编程：在计算总到达数前检查容量

每条任务用两个无符号 64 位整数表示行数和每行分块数。每线程检查二者的乘积能否作为 latch 初始计数，除法检查避免乘法溢出。空任务合法。输入 `[(0,8),(3,4),(2^63,2)]`，输出 `[1,1,0]`。

按一维网格启动至少与任务数相同的线程，输入与输出使用独立缓冲区。

```cpp
#include <asc/std/latch>
#include <asc/std/cstddef>

__global__ void validate_arrival_budget(const unsigned long long* jobs, int* valid, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto rows = jobs[2 * i];
    const auto tiles = jobs[2 * i + 1];
    constexpr auto maximum = static_cast<unsigned long long>(asc::std::latch::max());
    valid[i] = tiles == 0 || rows <= maximum / tiles;
}
```

## 关联API

- [`asc::std::latch`](latch.md)
- [本头文件的接口列表](asc_std_latch.md)
