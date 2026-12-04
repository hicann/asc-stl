# asc::std::latch::count_down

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

`asc::std::latch::count_down`减少latch计数但不等待归零。

标准语义参考：[cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch)。

## 函数原型

所属类型：[`asc::std::latch`](latch.md)。

```cpp
void count_down(ptrdiff_t update = 1) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `update` | 输入 | 本次减少的计数数量，须为正数且不超过剩余计数。 |

## 返回值说明

无返回值。

## 约束说明

在 950PR 上，一个线程先在对齐的全局内存中构造对象，其他 SIMT 线程才能使用它。待所有线程使用完毕，再析构对象。Host 可使用普通内存，AI Core SIMD 无法构造此对象。

## 调用示例

用一个 SIMT 线程执行。`out` 指向可写入 2 个 `int` 的全局内存。在另一块全局内存 `storage` 中构造对象，该内存至少有 `sizeof(Counter)` 字节，按 `alignof(Counter)` 对齐。显式 ptrdiff_t 参数 2 使计数由 3 变 1。省略参数时减 1，因此第二次观察为真。传入的更新量应为正且不超过剩余计数。预期写入 `[0, 1]`。

```cpp
#include <asc/std/latch>
#include <asc/std/new>

namespace s = asc::std;

extern "C" __global__ void example_latch_latch_count_down(int* out, void* storage)
{
    using Counter = s::latch;
    auto* gate = ::new (storage) Counter(3);
    gate->count_down(2);
    out[0] = gate->try_wait();
    gate->count_down();
    out[1] = gate->try_wait();
    gate->~Counter();
}
```

## 关联API

- [`asc::std::latch`](latch.md)
- [本头文件的接口列表](asc_std_latch.md)
