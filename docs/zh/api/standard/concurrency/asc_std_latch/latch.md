# asc::std::latch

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

`asc::std::latch`用递减计数协调线程等待一次性完成条件。

标准语义参考：[cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch)。

## 声明

```cpp
namespace asc::std {
class latch {
public:
    static constexpr ptrdiff_t max() noexcept;
    explicit constexpr latch(ptrdiff_t expected) noexcept;
    latch(const latch&) = delete;
    latch& operator=(const latch&) = delete;
    void count_down(ptrdiff_t update = 1) noexcept;
    bool try_wait() const noexcept;
    void wait() const noexcept;
    void arrive_and_wait(ptrdiff_t update = 1) noexcept;
};
} // namespace asc::std
```

## 约束说明

在 950PR 上，一个线程先在对齐的全局内存中构造对象，其他 SIMT 线程才能使用它。待所有线程使用完毕，再析构对象。Host 可使用普通内存，AI Core SIMD 无法构造此对象。

对象禁止复制构造和复制赋值，示例在编译时检查这两项限制。各线程通过指针或引用访问同一个对象。

## 调用示例

用一个 SIMT 线程执行。`out` 指向可写入 3 个 `int` 的全局内存。在另一块全局内存 `storage` 中构造对象，该内存至少有 `sizeof(Counter)` 字节，按 `alignof(Counter)` 对齐。初始计数 2 表示还需要两次到达。单个 SIMT 线程先减 1，此时未完成；在最后一次到达时调用 arrive_and_wait() 使计数归零，等待随即返回。所有观察均发生在对象析构前。预期写入 `[0, 0, 1]`。

```cpp
#include <asc/std/latch>
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ void example_latch_latch(int* out, void* storage)
{
    using Counter = s::latch;
    static_assert(!s::is_copy_constructible_v<Counter>);
    static_assert(!s::is_copy_assignable_v<Counter>);
    auto* gate = ::new (storage) Counter(2);
    out[0] = gate->try_wait();
    gate->count_down();
    out[1] = gate->try_wait();
    gate->arrive_and_wait();
    out[2] = gate->try_wait();
    gate->~Counter();
}
```

## 关联API

- [本头文件的接口列表](asc_std_latch.md)
