# asc::ub_span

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

头文件为 `<asc/memory>`。

`asc::ub_span<T>` 保存核内缓冲区（UB）中连续元素的首地址和个数。通过下标访问或切片时，读写的是原来的内存。

## 构造视图

```cpp
constexpr ub_span() noexcept;
constexpr ub_span(pointer data, size_type size) noexcept;
```

默认构造得到空视图。传入 `data` 和 `size` 时，从 `data` 开始借用 `size` 个 `T` 元素。例如，`asc::ub_span<const int> view(ptr, 4)` 可读取从 `ptr` 开始的 4 个整数。

## 约束说明

- 开启断言时，`operator[]` 检查 `index < size()`，`size_bytes()` 检查字节数能否用 `size_type` 表示。切片越界仍返回空视图。
在 AIV 控制段，`pointer` 为 `__ubuf__ T*`。Host 侧为 `T*`。Host 可保存 UB 的地址和长度，访问 UB 数据须在设备侧进行。

底层内存须在使用视图期间有效。`view[i]` 要求 `i < view.size()`。调用 `first`、`last` 或 `subspan` 时，如果请求的区间超出视图，返回空视图。

## 调用示例

对调用方提供的连续存储就地缩放。输入为 1、2、3，factor 为 2 时，原存储变为 2、4、6。

```cpp
#include <asc/memory>

__aicore__ inline void scale_tile(__ubuf__ float* data, unsigned count, float factor)
{
    asc::ub_span<float> tile(data, count);
    for (unsigned i = 0; i < tile.size(); ++i) {
        tile[i] *= factor;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_memory.md)
