# asc::std::barrier::max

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

头文件路径为：`<asc/std/barrier>`。

`asc::std::barrier::max`返回构造时可传入的最大预期到达数 9223372036854775807。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier)。

## 函数原型

所属类型：[`asc::std::barrier`](barrier.md)。

```cpp
static constexpr long long max() noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `long long` | 返回构造时可传入的最大预期到达数 9223372036854775807。 |

## 约束说明

这是静态成员，可直接通过 `barrier<>::max()` 查询，无需构造屏障对象。

## 调用示例

### SIMT 编程：校验逻辑到达预算

输入为非负逻辑分片数，以 64 位无符号数表示。每个线程检查一个分片数是否在屏障可表示的范围内。输入 [0,1,9223372036854775807,9223372036854775808] 输出 [1,1,1,0]。

按一维网格启动至少与任务数相同的线程，输入与输出使用独立缓冲区。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void check_phase_capacity(const unsigned long long* input, int* output, unsigned count)
{
    const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < count) {
        constexpr auto limit = static_cast<unsigned long long>(asc::std::barrier<>::max());
        output[i] = input[i] <= limit;
    }
}
```

## 关联API

- [`asc::std::barrier`](barrier.md)
- [本头文件的接口列表](asc_std_barrier.md)
