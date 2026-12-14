# asc::std::barrier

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

`asc::std::barrier`协调参与线程按阶段会合。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier)。

## 声明

```cpp
namespace asc::std {
template<class CompletionFunction = __barrier_detail::__empty_completion> class barrier {
public:
    class arrival_token;
    explicit barrier(long long expected, CompletionFunction completion = CompletionFunction());
    barrier(const barrier&) = delete;
    barrier& operator=(const barrier&) = delete;
    static constexpr long long max() noexcept;
    arrival_token arrive(long long update = 1);
    void wait(arrival_token&& token) const;
    void arrive_and_wait();
    void arrive_and_drop();
};
} // namespace asc::std
```

以上为 Host 和 AI Core SIMT 的成员摘要。AI Core SIMD 分支删除带计数的构造函数，也没有 max、arrive、wait 或两种组合操作。对象不能复制或移动，应在最终使用的地址上构造。

## 约束说明

一个阶段收齐所有到达后，最后一个登记到达的线程执行回调，随后开始新阶段。参与同一屏障的线程共享同一个对象。在 AI Core SIMT 中，先在 GM 中构造该对象，再让其他线程访问它。

## 调用示例

### SIMT 编程：按阶段归并分块和

线程 0 和 1 各求两个相邻输入的和，最后一个到达者调用完成函数合并暂存结果。输入 [2,3,4,8] 输出 17。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::barrier<PublishTotal>)` 与 `alignof(asc::std::barrier<PublishTotal>)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

struct PublishTotal {
    const int* partials;
    int* total;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept
    {
        *total = partials[0] + partials[1];
    }
};
#include <asc/std/utility>

__global__ void center_row_pairs(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<PublishTotal>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(2, PublishTotal{partials, output});
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    if (lane < 2) {
        partials[lane] = input[2 * lane] + input[2 * lane + 1];
        gate->arrive();
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->~Gate();
    }
}
```

SIMD 核无法构造此屏障，以下示例应编译失败。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

extern "C" __global__ __vector__ void rejected_example_barrier_barrier(__gm__ int* out)
{
    asc::std::barrier<> gate(1);
    out[0] = sizeof(gate) > 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_barrier.md)
