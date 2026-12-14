# asc::std::kill_dependency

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

`asc::std::kill_dependency`在不改变值的前提下去除其依赖链标记。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 函数原型

```cpp
namespace asc::std {
template<class T> constexpr T kill_dependency(T value) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 传入值与返回值的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 从依赖链取得的值；原样返回该值并切断其与之前求值的依赖顺序关系。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T` | 返回与输入相同的值，同时去除该表达式的依赖链标记。 |

## 约束说明

- constexpr/noexcept。
- Host、AI Core SIMD编程 和AI Core SIMT编程。

## 调用示例

### SIMT 编程：发布或汇总分块状态

线程 0 写入部分和后发布就绪位，线程 1 检查就绪状态后读取并合并数据。输入 [6,3] 输出 [9]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。payload 另有两个全局 int 槽位。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void kill_dependency_kernel(const int* input, int* output, void* storage, int* payload)
{
    using Cell = asc::std::atomic<int>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{0};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        payload[0] = input[0];
        cell->store(1, asc::std::memory_order_release);
    }
    asc_syncthreads();
    if (lane == 1) {
        const int tile = asc::std::kill_dependency(cell->load(asc::std::memory_order_acquire));
        output[0] = tile == 1 ? payload[0] + input[1] : -1;
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

### SIMD 编程：按已发布的编号搬运诊断块

此前阶段已完成数据发布，每组输入为 24 个 `int`。首个八元素块的第一个值是诊断块编号，后面两个八元素块存放候选诊断数据。每个向量核处理一组，用 `kill_dependency` 取得编号，按编号将选中的 32 字节从 GM 搬入 UB 再写回 GM。编号 `0` 选择第一块，编号 `1` 选择第二块。其他编号保留该组原输出。输入、输出首地址均按 32 字节对齐。

```cpp
#include <asc/std/atomic>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_diagnostic_tile(__gm__ int* input, __gm__ int* output, unsigned groups)
{
    asc_init();
    const unsigned group = block_idx;
    if (group >= groups) {
        return;
    }
    __gm__ int* record = input + 24 * static_cast<unsigned long long>(group);
    const int tile = asc::std::kill_dependency(record[0]);
    if (tile < 0 || tile > 1) {
        return;
    }
    __ubuf__ int values[8];
    asc_copy_gm2ub(values, record + 8 * (tile + 1), sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * static_cast<unsigned long long>(group), values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_atomic.md)
