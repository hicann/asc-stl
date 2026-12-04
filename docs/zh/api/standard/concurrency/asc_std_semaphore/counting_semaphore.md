# asc::std::counting_semaphore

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

`asc::std::counting_semaphore`用许可计数协调线程获取与释放资源。

标准语义参考：[cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore)。

## 声明

```cpp
namespace asc::std {
template<ptrdiff_t least_max_value = INT_MAX>
class counting_semaphore {
public:
    static constexpr long long max() noexcept;
    explicit counting_semaphore(long long initial) noexcept;
    counting_semaphore(const counting_semaphore&) = delete;
    counting_semaphore& operator=(const counting_semaphore&) = delete;
    void release(long long update = 1) noexcept;
    bool try_acquire() noexcept;
    void acquire() noexcept;
};
} // namespace asc::std
```

以上为 SIMT 可用的声明。Host 构造函数的 initial 参数另有默认值 0。least_max_value 是非负的 ptrdiff_t 模板实参，本实现的 max() 返回它的 long long 值。支持无超时阻塞获取和非阻塞尝试获取。没有 try_acquire_for 或 try_acquire_until 成员。

## 约束说明

在 950PR 上，一个线程先在对齐的全局内存中构造对象，其他 SIMT 线程才能使用它。待所有线程使用完毕，再析构对象。Host 可使用普通内存，AI Core SIMD 无法构造此对象。

对象禁止复制构造和复制赋值，示例在编译时检查这两项限制。各线程通过指针或引用访问同一个对象。

## 调用示例

用一个 SIMT 线程执行。`out` 指向可写入 3 个 `int` 的全局内存。在另一块全局内存 `storage` 中构造对象，该内存至少有 `sizeof(Counter)` 字节，按 `alignof(Counter)` 对齐。模板实参 3 指定所需的最大许可数，构造参数 1 是初始可用数。取走第一个许可后批量放回两个。acquire() 取走一个，随后只剩一个可被 try_acquire() 取走。预期写入 `[1, 1, 0]`。

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ void example_semaphore_counting_semaphore(int* out, void* storage)
{
    using Counter = s::counting_semaphore<3>;
    static_assert(!s::is_copy_constructible_v<Counter>);
    static_assert(!s::is_copy_assignable_v<Counter>);
    auto* gate = ::new (storage) Counter(1);
    out[0] = gate->try_acquire();
    gate->release(2);
    gate->acquire();
    out[1] = gate->try_acquire();
    out[2] = gate->try_acquire();
    gate->~Counter();
}
```

## 关联API

- [本头文件的接口列表](asc_std_semaphore.md)
