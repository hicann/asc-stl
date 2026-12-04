# asc::std::barrier::arrive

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

`asc::std::barrier::arrive`登记当前参与者到达同步阶段并标识本次到达所属的阶段，可移动给同一屏障的 `wait`。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier)。

## 函数原型

所属类型：[`asc::std::barrier`](barrier.md)。

```cpp
arrival_token arrive(long long update = 1);
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `update` | 输入 | 本次登记的到达数量，类型为 long long，默认 1。必须大于 0 且不超过本阶段尚待登记的数量。先前一次 `arrive_and_drop()` 在本阶段已登记一次到达，并把后续阶段的预期数减一。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `arrival_token` | 标识本次到达所属的阶段，可移动给同一屏障的 `wait`。 |

## 约束说明

此调用登记到达后即返回令牌。如果本次登记使剩余计数降为零，先执行阶段回调，再返回令牌。

计数范围与阶段约束见[C++ 标准草案的 barrier 约束](https://eel.is/c++draft/thread.barrier.class)。

## 调用示例

以一个线程块中的一个 SIMT 线程执行。out 指向可容纳 3 个 int 的全局内存。storage 是与 out 分开的、可容纳 256 字节且满足 gate 对齐要求的 GM。回调将偏移 128 字节处的计数加一。未给参数时 update 为 1。首阶段先扣 1、再扣 2，第二阶段一次扣 3。update 是 long long，须大于 0 且不得超过当前剩余计数；最后一次到达调用回调，剩余名额重置后才公布新阶段。预期写入 `[0, 1, 2]`。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

struct count_phase {
    int* completed;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept { ++*completed; }
};

extern "C" __global__ void example_barrier_barrier_arrive(int* out, void* storage)
{
    using gate = s::barrier<count_phase>;
    static_assert(sizeof(gate) <= 128);
    auto* completed = ::new (static_cast<unsigned char*>(storage) + 128) int{0};
    auto* b = ::new (storage) gate(3, count_phase{completed});
    auto first = b->arrive();
    out[0] = *completed;
    auto rest = b->arrive(2);
    out[1] = *completed;
    b->wait(s::move(first));
    b->wait(s::move(rest));
    auto all = b->arrive(3);
    b->wait(s::move(all));
    out[2] = *completed;
    b->~gate();
}
```

## 关联API

- [`asc::std::barrier`](barrier.md)
- [本头文件的接口列表](asc_std_barrier.md)
