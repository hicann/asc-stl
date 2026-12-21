# asc::std::atomic_ref::fetch_and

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

`asc::std::atomic_ref::fetch_and` 原子执行按位与并返回修改前的值。

该接口的可用位置为 Host、AI Core SIMT 编程。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 函数原型

```cpp
T asc::std::atomic_ref::fetch_and(T value, asc::std::memory_order order = asc::std::memory_order_seq_cst) const noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 与目标对象当前值做按位与的整数值。 |
| `order` | 输入 | 本次操作的内存序，默认为 memory_order_seq_cst。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T` | 返回修改前的值。 |

## 约束说明

- 被引用对象的生命周期须覆盖所有指向它的 `atomic_ref`。这些引用存在期间，须通过 `atomic_ref` 访问该对象。
- 在纯 SIMT 中，共享的 32 位和 64 位整数对象均须位于 GM，且在并发访问前完成初始化。

## 调用示例

### SIMT 编程：合并通道过滤条件

线程 0 和 1 分别通过自己的 atomic_ref 操作同一全局状态字。前两项记录两次调用的返回值，最后一项记录状态字的终值。输入 [15,13,7] 输出 [15,13,5]。

使用一个含 32 个线程的一维线程块，state 为独立、自然对齐的全局 int。初始化完毕后所有并发访问都经过 atomic_ref。

```cpp
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

__global__ void atomic_ref_fetch_and_kernel(const int* input, int* output, int* state)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        *state = input[0];
    }
    asc_syncthreads();
    if (lane == 0) {
        const asc::std::atomic_ref<int> word(*state);
        output[0] = word.fetch_and(input[1]);
    }
    asc_syncthreads();
    if (lane == 1) {
        const asc::std::atomic_ref<int> word(*state);
        output[1] = word.fetch_and(input[2], asc::std::memory_order_relaxed);
        output[2] = word.load();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_atomic.md)
