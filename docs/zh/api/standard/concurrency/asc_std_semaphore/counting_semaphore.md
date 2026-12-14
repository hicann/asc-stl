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

### SIMT 编程：分发两个已就绪的分块

线程 0 计算两个分块各自的绝对值之和，并发布两份许可。线程 1 和 2 各取一份并写出各自分块的结果。输入 [-2,5,3,-1] 输出 [7,4]。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::counting_semaphore<2>)` 与 `alignof(asc::std::counting_semaphore<2>)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void consume_tile_pairs(const int* input, int* output, int* partials, void* storage)
{
    using Slots = asc::std::counting_semaphore<2>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Slots(0);
    }
    asc_syncthreads();
    auto* slots = static_cast<Slots*>(storage);
    if (lane == 0) {
        for (unsigned i = 0; i < 2; ++i) {
            const int a = input[2 * i];
            const int b = input[2 * i + 1];
            partials[i] = (a < 0 ? -a : a) + (b < 0 ? -b : b);
        }
        slots->release(2);
    }
    asc_syncthreads();
    if (lane == 1 || lane == 2) {
        slots->acquire();
        output[lane - 1] = partials[lane - 1];
    }
    asc_syncthreads();
    if (lane == 0) {
        slots->~Slots();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_semaphore.md)
