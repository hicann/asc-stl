# asc::std::counting_semaphore::counting_semaphore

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

在 `<asc/std/semaphore>` 中，构造函数建立指定初始许可数的对象。第一次访问前须由单个参与者完成初始化。

## 函数原型

AI Core SIMT 中需显式传入 initial。Host 可省略该参数，初值默认为 0。

```cpp
// AI Core SIMT
explicit counting_semaphore(long long initial) noexcept;

// Host
explicit counting_semaphore(long long initial = 0) noexcept;
```

## 参数说明

`initial` 为 long long，范围是闭区间 [0, max()]。模板的容量参数与构造时已有的许可数可以不同。

## 返回值说明

无返回值。

## 约束说明

在 950PR 上，一个线程先在对齐的全局内存中构造对象，其他 SIMT 线程才能使用它。待所有线程使用完毕，再析构对象。Host 可使用普通内存，AI Core SIMD 无法构造此对象。

## 调用示例

以一个 SIMT 线程执行。out 指向可写 4 个 int 的全局内存；storage 指向另一块至少 sizeof(Counter) 字节并满足 alignof(Counter) 的全局内存。先以初始值 0 构造，第一次非阻塞尝试失败。析构后在同一存储以容量上限 2 重建；两次尝试成功，第三次失败。预期写入 `[0, 1, 1, 0]`。

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>

namespace s = asc::std;

extern "C" __global__ void example_semaphore_counting_semaphore_counting_semaphore(int* out, void* storage)
{
    using Counter = s::counting_semaphore<2>;
    auto* gate = ::new (storage) Counter(0);
    out[0] = gate->try_acquire();
    gate->~Counter();
    gate = ::new (storage) Counter(Counter::max());
    out[1] = gate->try_acquire();
    out[2] = gate->try_acquire();
    out[3] = gate->try_acquire();
    gate->~Counter();
}
```

## 关联API

- [本头文件的接口列表](asc_std_semaphore.md)
