# asc::std::latch::try_wait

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

`asc::std::latch::try_wait`非阻塞判断latch是否已经归零。

标准语义参考：[cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch)。

## 函数原型

所属类型：[`asc::std::latch`](latch.md)。

```cpp
bool try_wait() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 计数为零时立即返回 true，尚有到达未登记时返回 false；查询不改变计数。 |

## 约束说明

在 950PR 上，一个线程先在对齐的全局内存中构造对象，其他 SIMT 线程才能使用它。待所有线程使用完毕，再析构对象。Host 可使用普通内存，AI Core SIMD 无法构造此对象。

## 调用示例

### SIMT 编程：探测行结果是否可以发布

将两个非负输入相加。完成第一项后先尝试发布：计数仍为 1，线程 0 写 −1 表示结果尚不可用；第二项完成后再次查询，发布最终结果。两次查询都不消耗计数。输入 `[7,9]` 输出 `[-1,16]`。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::latch)` 与 `alignof(asc::std::latch)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/latch>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void preview_completed_row(const int* input, int* output, int* partials, void* storage)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) asc::std::latch(2);
    }
    asc_syncthreads();
    auto* gate = static_cast<asc::std::latch*>(storage);
    if (lane == 0) {
        partials[0] = input[0];
        gate->count_down();
        output[0] = gate->try_wait() ? partials[0] : -1;
    }
    asc_syncthreads();
    if (lane == 1) {
        partials[1] = input[1];
        gate->count_down();
    }
    asc_syncthreads();
    if (lane == 0) {
        output[1] = gate->try_wait() ? partials[0] + partials[1] : -1;
        gate->~latch();
    }
}
```

## 关联API

- [`asc::std::latch`](latch.md)
- [本头文件的接口列表](asc_std_latch.md)
