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

以一个线程块中的一个 SIMT 线程执行。out 指向可容纳 3 个 int 的全局内存。storage 是独立、对齐且能容纳 barrier<> 的 GM。max() 的返回类型是 long long，本实现返回 9223372036854775807。例中按上界构造对象，再一次登记相同数目的到达；wait 返回后置 1，说明上界计数的阶段已完成。这一数值表示计数范围。预期写入 `[1, 1, 1]`。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/limits>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ void example_barrier_barrier_max(int* out, void* storage)
{
    using gate = s::barrier<>;
    constexpr long long limit = gate::max();
    static_assert(s::is_same_v<decltype(gate::max()), long long>);
    out[0] = limit == s::numeric_limits<long long>::max();
    out[1] = limit >= 2;
    auto* b = ::new (storage) gate(limit);
    auto token = b->arrive(limit);
    b->wait(static_cast<gate::arrival_token&&>(token));
    out[2] = 1;
    b->~gate();
}
```

## 关联API

- [`asc::std::barrier`](barrier.md)
- [本头文件的接口列表](asc_std_barrier.md)
