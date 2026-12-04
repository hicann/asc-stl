# asc::std::binary_semaphore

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

头文件为 `<asc/std/semaphore>`。

`asc::std::binary_semaphore`提供最大许可数为一的计数信号量别名。

标准语义参考：[cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore)。

## 声明

```cpp
namespace asc::std {
using binary_semaphore = counting_semaphore<1>;
} // namespace asc::std
```

## 约束说明

在 950PR 上，一个线程先在对齐的全局内存中构造对象，其他 SIMT 线程才能使用它。待所有线程使用完毕，再析构对象。Host 可使用普通内存，AI Core SIMD 无法构造此对象。

对象的复制构造和复制赋值均已删除。线程通过指针或引用访问同一个同步对象。

## 调用示例

用一个 SIMT 线程执行。`out` 指向可写入 3 个 `int` 的全局内存。在另一块全局内存 `storage` 中构造对象，该内存至少有 `sizeof(Counter)` 字节，按 `alignof(Counter)` 对齐。binary_semaphore 是 counting_semaphore<1> 的别名。初始的一个许可可领取一次，再领取会失败。归还一个许可后又能领取一次。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>

namespace s = asc::std;

extern "C" __global__ void example_semaphore_binary_semaphore(int* out, void* storage)
{
    using Counter = s::binary_semaphore;
    auto* gate = ::new (storage) Counter(1);
    out[0] = gate->try_acquire();
    out[1] = gate->try_acquire();
    gate->release();
    out[2] = gate->try_acquire();
    gate->~Counter();
}
```

## 关联API

- [本头文件的接口列表](asc_std_semaphore.md)
