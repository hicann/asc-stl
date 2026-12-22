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

先构造对象，再让其他线程使用它。SIMT 线程共享的屏障需要放在 GM 中，且存储地址和大小须满足屏障类型的要求。若回调保存指针，须保证所有可能执行该回调的线程都能访问指向的对象。共享计数器也应放在 GM 中。

计数范围与阶段约束见[C++ 标准草案的 barrier 约束](https://eel.is/c++draft/thread.barrier.class)。

指定回调时，构造函数从按值形参移动或复制构造其成员。示例通过第二个参数传入 `AddBias{output}`，将输出地址保存在完成函数对象中。回调无参数、无返回值需求且调用须不抛出异常；回调返回后进入下一阶段。拷贝构造已删除，亦未提供移动构造。

## 调用示例

### SIMT 编程：为分块选择完成函数

线程 0 构造初始计数为 2 的屏障，把原始值写入 `output[1]` 并登记到达。线程 1 将偏置写入 `output[0]`，最后一次到达触发 `AddBias`，将原始值加到偏置上。输入 `[8, 3]` 时，输出 `[11, 8]` 分别保存加偏置后的值与原始值。

启动一个含 32 个线程的一维线程块。输入和输出各容纳两个 `int`，使用独立缓冲区。为 `storage` 单独分配满足 `sizeof(asc::std::barrier<AddBias>)` 和 `alignof(asc::std::barrier<AddBias>)` 要求的全局内存。全部线程参与块内同步，只有线程 0 和线程 1 向屏障登记到达。

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

struct AddBias {
    int* output;

    CANN_ASC_STL_HOST_SIMT_API void operator()() noexcept
    {
        output[0] += output[1];
    }
};

__global__ void configure_tile_completion(const int* input, int* output, void* storage)
{
    using Gate = asc::std::barrier<AddBias>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(2, AddBias{output});
    }
    asc_syncthreads();

    auto* gate = static_cast<Gate*>(storage);
    if (lane == 0) {
        output[1] = input[0];
        gate->arrive();
    }
    asc_syncthreads();
    if (lane == 1) {
        output[0] = input[1];
        gate->arrive_and_wait();
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->~Gate();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_barrier.md)
