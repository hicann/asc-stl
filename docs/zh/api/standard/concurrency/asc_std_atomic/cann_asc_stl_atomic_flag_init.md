# CANN_ASC_STL_ATOMIC_FLAG_INIT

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

头文件路径为：`<asc/std/atomic>`。

`CANN_ASC_STL_ATOMIC_FLAG_INIT`提供`atomic_flag`的静态初始化形式。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 声明

```cpp
#define CANN_ASC_STL_ATOMIC_FLAG_INIT {}
```

## 约束说明

- 本宏展开为标志对象的初始化列表，使[atomic_flag](atomic_flag.md)初始值为`false`。
- 初始化仅可用于Host或AI Core SIMT编程中，须在其他线程并发访问前完成；SIMT共享对象须位于GM。

## 调用示例

### SIMT 编程：检查分块预留标志

两个线程分阶段使用同一标志。布尔输出中 0 为未预留，1 为已预留；末项为可以交给下个阶段的分块编号。输入 [8] 输出 [0,1,8]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。payload 另有两个全局 int 槽位。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void cann_asc_stl_atomic_flag_init_kernel(const int* input, int* output, void* storage, int* payload)
{
    using Cell = asc::std::atomic_flag;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell CANN_ASC_STL_ATOMIC_FLAG_INIT;
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        output[0] = cell->test_and_set();
        payload[0] = input[0];
    }
    asc_syncthreads();
    if (lane == 1) {
        output[1] = cell->test_and_set(asc::std::memory_order_acquire);
        output[2] = payload[0];
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_atomic.md)
