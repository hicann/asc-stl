# asc::std::counting_semaphore::max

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

头文件为 `<asc/std/semaphore>`。

`asc::std::counting_semaphore::max`返回该类型允许的最大值。

标准语义参考：[cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore)。

## 函数原型

所属类型：[`asc::std::counting_semaphore`](counting_semaphore.md)。

```cpp
static constexpr long long max() noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `long long` | 返回该类型允许的最大值。 |

## 约束说明

在 Host 或 AI Core SIMT 代码中直接调用静态成员 `max()` 即可，无需创建同步对象。

## 调用示例

### SIMT 编程：限制可同时发布的分块数

每个线程处理一个非负批大小，将本次可发布的分块数限制为三个。输入 [0,1,3,8] 输出 [0,1,3,3]。

按一维网格启动至少与任务数相同的线程，输入与输出使用独立缓冲区。

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void limit_inflight_tiles(const int* input, int* output, unsigned count)
{
    const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < count) {
        constexpr auto capacity = asc::std::counting_semaphore<3>::max();
        output[i] = input[i] <= capacity ? input[i] : static_cast<int>(capacity);
    }
}
```

## 关联API

- [`asc::std::counting_semaphore`](counting_semaphore.md)
- [本头文件的接口列表](asc_std_semaphore.md)
