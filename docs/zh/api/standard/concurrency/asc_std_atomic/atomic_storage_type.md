# asc::std::atomic::storage_type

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

`asc::std::atomic::storage_type`标识原子对象保存的底层单元类型。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 声明

`storage_type`是当前整数或字符类型所用的32位或64位存储单元类型。以下通过公开别名获取`atomic<int>`对应的存储类型。

```cpp
using storage_type = asc::std::atomic<int>::storage_type;
```

## 约束说明

- 该别名为原子对象实际使用的整数存储类型，须以[atomic](atomic.md)支持的`T`实例化。
- `bool`及8位、16位数值使用32位存储单元；32位和64位数值使用相应位宽的存储单元。读取类型本身不执行原子操作。

## 调用示例

### SIMT 编程：维护分块有效元素数

以 static_assert 检查承载原子操作的存储类型能容纳公开的值类型。访问共享计数仍通过 `atomic<int>`。两个分块向同一已初始化的计数器提交有效元素数。输入 [2,3,5] 输出 [10]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_storage_type_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic<int>;
    static_assert(sizeof(Cell::storage_type) >= sizeof(Cell::value_type));
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{input[0]};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane < 2) {
        cell->fetch_add(input[lane + 1], asc::std::memory_order_relaxed);
    }
    asc_syncthreads();
    if (lane == 0) {
        output[0] = static_cast<int>(cell->load(asc::std::memory_order_relaxed));
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

## 关联API

- [`asc::std::atomic`](atomic.md)
- [本头文件的接口列表](asc_std_atomic.md)
