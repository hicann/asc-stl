# asc::std::array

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

头文件为 `<asc/std/array>`，适用于 C++17 及以上。Host、AI Core SIMD 和 AI Core SIMT 代码均可使用显式指定类型和长度的 `asc::std::array<T, Size>`。

`array` 在对象内部连续存放 `Size` 个 `T` 类型的元素，长度在编译时确定。例如，`asc::std::array<unsigned, 3>` 可以保存一个像素的三个通道，也可以保存三个通道的重排顺序。

标准语义参考：[cppreference `array`](https://en.cppreference.com/w/cpp/header/array)。

## 声明

```cpp
namespace asc::std {
template<class T, size_t Size> struct array;
template<class T> struct array<T, 0>;

template<class T, class... Args, enable_if_t<(is_same_v<T, Args> && ...), int> = 0>
array(T, Args...) -> array<T, 1 + sizeof...(Args)>;
} // namespace asc::std
```

## 模板参数

| 参数 | 含义 |
| --- | --- |
| `T` | 元素类型。例如，`unsigned` 可保存通道编号，`float` 可保存像素值。 |
| `Size` | 类型为 `asc::std::size_t` 的编译期常量，表示元素个数。允许取 0。 |

## 约束说明

- [`array::at`](array_at.md) 仅供开启异常且可用系统 `<stdexcept>` 的纯 Host 编译单元使用。越界时抛出 `std::out_of_range`。
- 在提供标准库的纯 Host 编译环境中，支持结构化绑定。绑定名的数量须与元素数量一致。引用绑定直接访问对应元素，常量数组的元素不能通过绑定修改。
- 在设备代码中显式写出元素类型和长度，例如 `asc::std::array<unsigned, 3> color{{10, 20, 30}};`。当前版本的类模板实参推导指引仅用于 Host，要求初始值的类型相同。

- `Size`是编译期元素数量，可以为0。`Size == 0`时没有可访问的元素，不能调用下标、`front`、`back`或`get`访问元素。
- `Size > 0`时，`T`须能作为内建数组的元素类型；填充、比较和交换等操作还要求`T`支持相应的元素操作。
- 元素存储位于`array`对象内部，不由容器动态分配；元素类型自身的资源操作仍由`T`决定。
- 异常规格以各操作的声明为准。例如，非空数组的`fill`未声明`noexcept`，成员`swap`的`noexcept`取决于元素是否可无异常交换。Device侧使用的元素操作须不抛出异常。

## 调用示例

下面两个 Kernel 都将 RGB 转成 BGR。通道按平面存放时，每个核可以一次搬运一个平面。通道按像素交错存放时，每个线程可以读取一个像素的三个通道，再写入独立的输出缓冲区。

### SIMD 编程：按平面重排一行图像

一行有 8 个像素，输入依次存放 8 个 R、8 个 G、8 个 B。启动 3 个向量核，分别负责一个输出平面。`source_plane` 在核的控制段按输出通道号查表，`{2, 1, 0}` 表示依次取 B、G、R 平面。实际搬运由 `asc_copy_gm2ub` 和 `asc_copy_ub2gm` 完成。

`rgb` 和 `bgr` 指向独立、32 字节对齐的全局内存缓冲区，各容纳 24 个 `float`。每个核搬运 32 字节，用同一个事件连接搬入与搬出，确保写回前片上缓冲区已收到数据。

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void reorder_planes(__gm__ float* rgb, __gm__ float* bgr)
{
    asc_init();
    constexpr unsigned pixels = 8;
    const asc::std::array<unsigned, 3> source_plane{{2, 1, 0}};
    const unsigned plane = block_idx;
    __ubuf__ float row[pixels];

    asc_copy_gm2ub(row, rgb + source_plane[plane] * pixels, sizeof(row));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(bgr + plane * pixels, row, sizeof(row));
    asc_sync();
}
```

| 输出位置 | `source_plane` 选中的输入 | 写入的 8 个值 |
| --- | --- | --- |
| `bgr[0..7]` | B 平面 | `[30, 31, 32, 33, 34, 35, 36, 37]` |
| `bgr[8..15]` | G 平面 | `[20, 21, 22, 23, 24, 25, 26, 27]` |
| `bgr[16..23]` | R 平面 | `[10, 11, 12, 13, 14, 15, 16, 17]` |

上表输入依次为 R 平面 `10…17`、G 平面 `20…27`、B 平面 `30…37`。每个平面内部的像素顺序保持不变。

### SIMT 编程：按像素交换红蓝通道

输入采用交错布局，每三个相邻的 `unsigned` 表示一个 RGB 像素。使用一维网格，线程总数至少为 `pixels`，全局线程编号须能用 `unsigned` 表示。`rgb` 和 `bgr` 为独立缓冲区，各有 `3 × pixels` 个元素。

每个有效线程把一个像素读入自己的 `color`。此时 `front()` 是 R，`color[1]` 是 G，`back()` 是 B，按相反顺序写出即可。多出的线程在读取前返回。

```cpp
#include <asc/std/array>

__global__ void reorder_pixels(const unsigned* rgb, unsigned* bgr, unsigned pixels)
{
    const unsigned pixel = blockIdx.x * blockDim.x + threadIdx.x;
    if (pixel >= pixels) {
        return;
    }
    const auto base = static_cast<asc::std::size_t>(pixel) * 3;
    const asc::std::array<unsigned, 3> color{{rgb[base], rgb[base + 1], rgb[base + 2]}};
    bgr[base] = color.back();
    bgr[base + 1] = color[1];
    bgr[base + 2] = color.front();
}
```

当 `pixels = 2` 时，输入 `[10, 20, 30, 4, 5, 6]` 包含两个像素。线程 0 写出 `[30, 20, 10]`，线程 1 写出 `[6, 5, 4]`，最终输出为 `[30, 20, 10, 6, 5, 4]`。

### 设备端推导限制（预期编译失败）

设备端显式给出类型和长度，例如 `asc::std::array<int, 3>`。下面的写法会调用仅在 Host 支持的类模板实参推导指引。

```cpp
#include <asc/std/array>

extern "C" __global__ __vector__ void rejected_example_array_array(__gm__ int* out)
{
    asc::std::array values{2, 4, 6};
    out[0] = values[0];
}
```

## 关联API

- [`value_type`, `size_type`, `difference_type`, `reference`, `const_reference`, `pointer`, `const_pointer`, `iterator`, `const_iterator`, `reverse_iterator`, `const_reverse_iterator`](array_member_types.md)
- [`operator[]`, `front`, `back`, `data`, `elements`](array_element_access.md)
- [`begin`, `end`, `cbegin`, `cend`, `rbegin`, `rend`, `crbegin`, `crend`](array_iterators.md)
- [`empty`, `size`, `max_size`](array_capacity.md)
- [`fill`, `swap`](array_modifiers.md)

- [本头文件的接口列表](asc_std_array.md)

[完整使用示例](../../../../../../examples/standard/array_statistics/README.md)。
