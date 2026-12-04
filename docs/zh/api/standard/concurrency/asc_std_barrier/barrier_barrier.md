# asc::std::barrier::barrier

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

`asc::std::barrier::barrier`按本页所列构造形态初始化`barrier`对象。

`completion`为阶段完成函数对象：每轮（phase）所有参与线程到达屏障且到达计数计满时，由其中一个线程以无参形式调用；完成函数的调用必须不抛出异常。省略第二个实参时会默认构造所选的 CompletionFunction；barrier<> 的默认类型是空操作。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier)。

## 函数原型

```cpp
explicit barrier(long long expected, CompletionFunction completion = CompletionFunction());
barrier(const barrier&) = delete;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `expected` | 输入 | 初始到达计数，类型为 long long，有效范围为 0 到 max()（含两端）。初值为 0 的对象只可销毁；正数表示首个阶段需登记的到达数量。 |
| `completion` | 输入 | 按值传入的函数对象。当本阶段剩余到达数减为零时，最后一次登记到达的线程调用它一次。 |

## 返回值说明

无返回值。

## 约束说明

先构造对象，再让其他线程使用它。SIMT 线程共享的屏障需要放在 GM 中，且存储地址和大小须满足屏障类型的要求。

计数范围与阶段约束见[C++ 标准草案的 barrier 约束](https://eel.is/c++draft/thread.barrier.class)。

指定回调时，构造函数从按值形参移动或复制构造其成员。示例的 count_phase 必须显式接收计数地址且只可移动，因而必须通过第二个参数传入。回调无参数、无返回值需求且调用须不抛出异常；回调返回后进入下一阶段。拷贝构造已删除，亦未提供移动构造。

## 调用示例

以一个线程块中的一个 SIMT 线程执行。out 指向可容纳 3 个 int 的全局内存。storage 是与 out 分开的、可容纳 256 字节且满足 gate 对齐要求的 GM。回调将偏移 128 字节处的计数加一。二参数形式将初始计数设为 2，并保存自定义回调；构造不会调用回调。销毁后复用同一存储，以单参数 1 选择默认空回调。最后演示零计数对象的边界：构造后直接销毁。预期写入 `[0, 1, 1]`。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/utility>

namespace s = asc::std;

struct count_phase {
    int* completed;
    CANN_ASC_STL_HOST_SIMT_API explicit count_phase(int* count) noexcept : completed(count) {}
    count_phase(const count_phase&) = delete;
    CANN_ASC_STL_HOST_SIMT_API count_phase(count_phase&&) noexcept = default;
    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept { ++*completed; }
};

extern "C" __global__ void example_barrier_barrier_barrier(int* out, void* storage)
{
    using gate = s::barrier<count_phase>;
    static_assert(sizeof(gate) <= 128);
    auto* completed = ::new (static_cast<unsigned char*>(storage) + 128) int{0};
    auto* b = ::new (storage) gate(2, count_phase{completed});
    out[0] = *completed;
    auto first = b->arrive(2);
    b->wait(s::move(first));
    out[1] = *completed;
    b->~gate();
    using empty_gate = s::barrier<>;
    auto* one = ::new (storage) empty_gate(1);
    one->arrive_and_wait();
    out[2] = *completed;
    one->~empty_gate();
    auto* zero = ::new (storage) empty_gate(0);
    zero->~empty_gate();
}
```

## 关联API

- [本头文件的接口列表](asc_std_barrier.md)
