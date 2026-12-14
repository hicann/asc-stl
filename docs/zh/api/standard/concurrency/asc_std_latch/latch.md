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

### SIMT 编程：合并两段行和

线程 0 和 1 各计算相邻两个输入的和，分别写入两个临时槽后报告到达。线程 0 收齐两段结果后写出整行之和。输入 `[2,5,7,3]` 输出 17。

以一个含 32 个线程的一维线程块启动。为 `storage` 提供满足 `sizeof(asc::std::latch)` 与 `alignof(asc::std::latch)` 的独立全局内存。 `partials` 为另一块可容纳 4 个 int 的全局内存。

```cpp
#include <asc/std/latch>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void sum_row_halves(const int* input, int* output, int* partials, void* storage)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) asc::std::latch(2);
    }
    asc_syncthreads();
    auto* gate = static_cast<asc::std::latch*>(storage);
    if (lane < 2) {
        partials[lane] = input[2 * lane] + input[2 * lane + 1];
        gate->count_down();
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->wait();
        output[0] = partials[0] + partials[1];
        gate->~latch();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_latch.md)
