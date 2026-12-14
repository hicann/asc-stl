# asc::std::atomic::atomic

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

头文件路径为：`<asc/std/atomic>`。

`asc::std::atomic::atomic`按本页所列构造形态初始化`atomic`对象。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 函数原型

### 原型1

```cpp
atomic() noexcept;
```

### 原型2

```cpp
constexpr atomic(T value) noexcept;
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 原子对象的初值；构造时写入，使初始状态确定。 |

## 返回值说明

无返回值。

## 约束说明

- `T`须为[atomic](atomic.md)支持的整数或字符类型，包括`bool`；复制构造已删除。
- 构造须在Host或AI Core SIMT编程中进行；SIMT线程共享的原子对象须位于GM，并在并发访问开始前完成构造。
- 默认构造将存储初始化为零；带值构造保存传入值。构造本身不为其他线程建立同步。

## 调用示例

### SIMT 编程：维护分块有效元素数

先默认构造并读取零值，再于原地址以输入计数构造，下一线程读取后加上新增项数。输入 [2,3] 输出 [0,5]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_atomic_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic<int>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        output[0] = cell->load();
        cell->~Cell();
        ::new (storage) Cell(input[0]);
    }
    asc_syncthreads();
    if (lane == 1) {
        output[1] = cell->load() + input[1];
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_atomic.md)
