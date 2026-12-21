# asc::std::atomic_ref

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

`asc::std::atomic_ref`以非拥有方式对已有对象执行原子操作。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 声明

```cpp
namespace asc::std {
template<class T> class atomic_ref;
} // namespace asc::std
```

## 约束说明

- T仅支持32位或64位的有符号、无符号整数，且不带cv限定；不接受bool、浮点或任意可平凡复制类型。

- 被引用对象的生命周期须覆盖所有指向它的 `atomic_ref`。这些引用存在期间，须通过 `atomic_ref` 访问该对象。
- 在纯 SIMT 中，共享的 32 位和 64 位整数对象均须位于 GM，且在并发访问前完成初始化。

## 调用示例

### SIMT 编程：就地更新分块计数

线程 0 和 1 分别通过自己的 atomic_ref 操作同一全局状态字。前两项记录两次调用的返回值，最后一项记录状态字的终值。输入 [2,4,8] 输出 [2,6,14]。

使用一个含 32 个线程的一维线程块，state 为独立、自然对齐的全局 int。初始化完毕后所有并发访问都经过 atomic_ref。

```cpp
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

__global__ void atomic_ref_kernel(const int* input, int* output, int* state)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        *state = input[0];
    }
    asc_syncthreads();
    if (lane == 0) {
        const asc::std::atomic_ref<int> word(*state);
        output[0] = word.fetch_add(input[1], asc::std::memory_order_relaxed);
    }
    asc_syncthreads();
    if (lane == 1) {
        const asc::std::atomic_ref<int> word(*state);
        output[1] = word.fetch_add(input[2], asc::std::memory_order_relaxed);
        output[2] = word.load();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_atomic.md)
