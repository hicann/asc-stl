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

以一个线程块中的一个 SIMT 线程执行。out 指向可容纳 4 个 int 的全局内存。storage 是与 out 分开的、可容纳 256 字节且满足 gate 对齐要求的 GM。回调将偏移 128 字节处的计数加一。expected=2 表示每个阶段需登记两次到达。第一次 arrive 后尚缺一次，回调次数仍是 0；arrive_and_wait 补足并完成第一阶段。第二阶段由一次 arrive(2) 登记两份。两个令牌都在对应阶段刚完成时等待。预期写入 `[0, 0, 1, 2]`。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

struct count_phase {
    int* completed;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept { ++*completed; }
};

extern "C" __global__ void example_barrier_barrier(int* out, void* storage)
{
    using gate = s::barrier<count_phase>;
    static_assert(sizeof(gate) <= 128);
    auto* completed = ::new (static_cast<unsigned char*>(storage) + 128) int{0};
    auto* b = ::new (storage) gate(2, count_phase{completed});
    out[0] = *completed;
    auto first = b->arrive();
    out[1] = *completed;
    b->arrive_and_wait();
    b->wait(s::move(first));
    out[2] = *completed;
    auto second = b->arrive(2);
    b->wait(s::move(second));
    out[3] = *completed;
    b->~gate();
}
```

下面独立的 AI Core SIMD Kernel 预期编译失败。此模式中 barrier 构造函数已删除；可运行示例使用 AI Core SIMT。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

extern "C" __global__ __vector__ void rejected_example_barrier_barrier(__gm__ int* out)
{
    s::barrier<> gate(1);
    out[0] = sizeof(gate) > 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_barrier.md)
