# asc::std::chrono::duration_values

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

头文件路径为：`<asc/std/chrono>`。

`asc::std::chrono::duration_values`为`Rep`提供零、最小值和最大值计数，供`duration`的zero/min/max使用；min取lowest而非最小正数。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 声明

```cpp
namespace asc::std::chrono {
template<class Rep> struct duration_values;
} // namespace asc::std::chrono
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Rep` | duration计数类型；zero/min/max须能由该类型表示。 |

## 约束说明

- 提供值运算以及六个显式关系运算符。

## 调用示例

每条记录读取一个已知毫秒数。将负的观测延迟裁剪为零。 输入 [-20, 0, 30]，按行输出 [0, 0, 30]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_duration_values(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Bounds = asc::std::chrono::duration_values<int>;
    const int lag = input[row];
    output[row] = lag < Bounds::zero() ? Bounds::zero() : lag;
}
```

## 关联API

- [本头文件的接口列表](asc_std_chrono.md)
