# asc::std::barrier::arrival_token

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

`asc::std::barrier::arrival_token`标识线程已到达的屏障阶段。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier)。

## 声明

所属类型：[`asc::std::barrier`](barrier.md)。

```cpp
class arrival_token;
```

当前实现只允许所属 barrier 从阶段编号创建令牌。下面是编译器隐式生成的公开成员；令牌可以复制、移动和赋值。

```cpp
arrival_token(const arrival_token&) = default;
arrival_token(arrival_token&&) = default;
arrival_token& operator=(const arrival_token&) = default;
arrival_token& operator=(arrival_token&&) = default;
```

## 约束说明

- 令牌必须由同一个barrier的arrive操作取得，并关联当前或紧前一个有效阶段；不得使用其他屏障的令牌或跨越有效阶段的旧令牌。barrier对象在等待返回前须保持有效。

复制或移动只会传递原阶段的标记，既不登记新的到达，也不延长该阶段的有效期。该实现不能默认构造令牌，也不能从一个整数直接构造令牌。示例从两个独立到达取得令牌，分别经过复制、移动、赋值后交给 wait。

## 调用示例

以一个线程块中的一个 SIMT 线程执行。out 指向可容纳 3 个 int 的全局内存。storage 是与 out 分开的、可容纳 256 字节且满足 gate 对齐要求的 GM。回调将偏移 128 字节处的计数加一。令牌由同一 barrier 的 arrive 返回，用于标记所属阶段。first、second 属于第一阶段，即使先后等待，完成次数仍为 1。next 属于第二阶段。令牌按右值传给 wait，只使用当前或紧邻上一阶段的令牌。预期写入 `[1, 1, 2]`。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>
#include <asc/std/type_traits>

namespace s = asc::std;

struct count_phase {
    int* completed;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept { ++*completed; }
};

extern "C" __global__ void example_barrier_barrier_arrival_token(int* out, void* storage)
{
    using gate = s::barrier<count_phase>;
    static_assert(sizeof(gate) <= 128);
    auto* completed = ::new (static_cast<unsigned char*>(storage) + 128) int{0};
    auto* b = ::new (storage) gate(2, count_phase{completed});
    using token = gate::arrival_token;
    static_assert(!s::is_default_constructible_v<token>);
    static_assert(!s::is_constructible_v<token, unsigned long long>);
    static_assert(s::is_copy_constructible_v<token> && s::is_copy_assignable_v<token>);
    static_assert(s::is_move_constructible_v<token> && s::is_move_assignable_v<token>);
    token first = b->arrive();
    token second = b->arrive();
    out[0] = *completed;
    token copied(first);
    token moved(s::move(second));
    copied = first;
    token forwarded(copied);
    forwarded = s::move(moved);
    b->wait(s::move(copied));
    b->wait(s::move(forwarded));
    out[1] = *completed;
    token next = b->arrive(2);
    b->wait(s::move(next));
    out[2] = *completed;
    b->~gate();
}
```

## 关联API

- [`asc::std::barrier`](barrier.md)
- [本头文件的接口列表](asc_std_barrier.md)
