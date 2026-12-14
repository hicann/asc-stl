# asc::std::all_of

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

头文件路径为：`<asc/std/algorithm>`。

`asc::std::all_of`检查范围内每个元素是否都满足谓词；在调用者所在执行主体内顺序执行。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template <class InputIterator, class Predicate>
[[nodiscard]] constexpr bool all_of(InputIterator first, InputIterator last, Predicate pred);
}  // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 读取输入范围元素的迭代器类型；须满足原型要求的遍历能力。 |
| `Predicate` | 判断元素是否满足条件的可调用对象类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `pred` | 输入 | 用于判断元素是否满足条件的可调用对象。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `bool` | 区间中所有元素都满足 `pred` 时返回 `true`，空区间也返回 `true`。 |

## 约束说明

`[first, last)` 必须是有效的输入区间。谓词接受一个元素，返回可转换为 `bool` 的结果。遇到第一个不满足条件的元素时返回 `false`。空区间返回 `true`，此时不会调用谓词。

## 调用示例

### SIMT 编程：标记有效检测框

目标检测的后处理需要剔除坐标越界或面积为零、宽高为负的检测框。输入 `boxes` 是按行连续存储的 `float` 数组，形状为 `[count, 4]`，每行依次存放归一化的左、上、右、下边界。输出 `valid` 为独立缓冲区，每个框占一个 `unsigned`。

按一维网格启动至少 `count` 个线程。每个线程处理一个框，先用 `asc::std::all_of` 顺序检查四个坐标是否都在闭区间 `[0, 1]` 内，再判断右边界是否大于左边界、下边界是否大于上边界。有效框写 1，其余写 0。超出 `count` 的线程直接返回。

```cpp
#include <asc/std/algorithm>

__global__ void mark_valid_boxes(const float* boxes, unsigned* valid, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const float* box = boxes + 4 * i;
    const bool in_bounds = asc::std::all_of(box, box + 4, [](float x) {
        return x >= 0.0f && x <= 1.0f;
    });
    valid[i] = in_bounds && box[0] < box[2] && box[1] < box[3];
}
```

| 输入框（左、上、右、下） | 输出 | 原因 |
| --- | --- | --- |
| `[0, 0, 1, 1]` | 1 | 恰好覆盖整幅图像，两个端点都允许。 |
| `[0, 0, 1.25, 1]` | 0 | 右边界超过 1。 |
| `[0.75, 0, 0.5, 1]` | 0 | 四个坐标均在范围内，但右边界小于左边界。 |
| `[0.25, 0.25, 0.75, 0.75]` | 1 | 坐标均在范围内，宽和高都大于零。 |

## 关联API

- [`asc::parallel::all_of`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_all_of.md)：使用执行策略提交异步设备操作。
