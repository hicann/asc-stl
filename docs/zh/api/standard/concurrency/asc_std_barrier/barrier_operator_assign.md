# asc::std::barrier::operator=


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

barrier 显式删除拷贝赋值运算符。到达计数、阶段和回调都属于同一屏障对象。共享同一阶段的线程应传递该对象的指针或引用。

## 声明

```cpp
barrier& operator=(const barrier&) = delete;
```

## 约束说明

删除拷贝操作也阻止隐式生成移动操作。即使源对象没有等待者，赋值仍是编译错误。

## 调用示例

以一个线程块中的一个 SIMT 线程执行。out 指向可容纳 4 个 int 的全局内存；storage 指向另一个能够存放 barrier<> 的对齐 GM 缓冲区。四个类型检查分别验证不支持拷贝构造、移动构造、拷贝赋值和移动赋值。通过引用在原对象上完成一次到达并销毁该对象。预期写入 `[1, 1, 1, 1]`。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ void example_barrier_barrier_operator_assign(int* out, void* storage)
{
    using gate = s::barrier<>;
    auto* b = ::new (storage) gate(1);
    gate& shared = *b;
    out[0] = !s::is_copy_constructible_v<gate>;
    out[1] = !s::is_move_constructible_v<gate>;
    out[2] = !s::is_copy_assignable_v<gate>;
    out[3] = !s::is_move_assignable_v<gate>;
    shared.arrive_and_wait();
    b->~gate();
}
```

以下 SIMT Kernel 应在编译时被拒绝。两侧引用代表两个已构造的 barrier；对左值使用赋值会选中已删除的运算符。

```cpp
#include <asc/std/barrier>

namespace s = asc::std;

extern "C" __global__ void rejected_example_barrier_barrier_operator_assign(int* out, void* storage)
{
    using gate = s::barrier<>;
    auto* gates = static_cast<gate*>(storage);
    gates[0] = gates[1];
}
```

## 关联API

- [asc::std::barrier](barrier.md)
- [本头文件的接口列表](asc_std_barrier.md)
