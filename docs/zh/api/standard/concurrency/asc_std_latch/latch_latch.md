# asc::std::latch::latch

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

`asc::std::latch::latch`按本页所列构造形态初始化`latch`对象。

标准语义参考：[cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch)。

## 函数原型

```cpp
constexpr explicit latch(ptrdiff_t expected) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `expected` | 输入 | 有符号 ptrdiff_t 初始计数，范围为 [0, max()]。零表示可以立即通过。 |

## 返回值说明

无返回值。

## 约束说明

在 950PR 上，一个线程先在对齐的全局内存中构造对象，其他 SIMT 线程才能使用它。待所有线程使用完毕，再析构对象。Host 可使用普通内存，AI Core SIMD 无法构造此对象。

## 调用示例

以一个线程块中的一个 SIMT 线程执行。out 指向可写 3 个 int 的全局内存。storage 是另一块全局内存，至少有 sizeof(Counter) 字节并满足 alignof(Counter)。初值为 0 时等待条件立即成立。析构后在原处用最大允许值重新构造，条件为假。一次扣除全部到达数后恰好归零，条件变为真。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/latch>
#include <asc/std/new>

namespace s = asc::std;

extern "C" __global__ void example_latch_latch_latch(int* out, void* storage)
{
    using Counter = s::latch;
    auto* gate = ::new (storage) Counter(0);
    out[0] = gate->try_wait();
    gate->~Counter();
    gate = ::new (storage) Counter(Counter::max());
    out[1] = gate->try_wait();
    gate->count_down(Counter::max());
    out[2] = gate->try_wait();
    gate->~Counter();
}
```

## 关联API

- [本头文件的接口列表](asc_std_latch.md)
