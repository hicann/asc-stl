# 头文件 asc/memory

用 [asc::std::span](../../../standard/containers/asc_std_span/span.md) 表示连续内存。连续的 Tensor API GM/UB 张量可直接初始化动态长度的标准视图，`asc::as_tensor` 将视图转换为一维 Tensor。地址查询和 UB 索引访存接口见下表。

本页对应[拓展侧头文件](../../../../../../experimental/include/asc/memory)。

## 使用方式

```cpp
#include <asc/memory>
```

## API列表

| 接口 | 可用位置 |
| --- | --- |
| [地址空间、对齐与临时存储](device/address.md) | SIMT 线程 |
| [Tensor 与 span 双向借用、按索引访存](device/indexed.md) | AIV 控制段 |
| [寄存器索引与带步幅的读写](device/registers.md) | SIMD VF |
| [指针属性查询](device/pointer.md) | Host |

## 调用条件与返回值

UB 索引读写继续检查由数据决定的索引范围、写入冲突和容量。即使关闭断言，调用方仍须检查 `gather`、`scatter` 的状态重载。索引无效返回 `invalid_argument`，容量不足返回 `insufficient_storage`。寄存器重载保留各自的值或写入语义。

返回 `execution_status` 时先检查 `success()`。只有 `code()` 为 `execution_errc::backend_error` 时，`native_code()` 才保留后端错误码。这些检查在关闭断言时仍然有效。
