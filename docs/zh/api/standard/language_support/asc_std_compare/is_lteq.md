# asc::std::is_lteq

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

头文件路径为：`<asc/std/compare>`。

`asc::std::is_lteq` 计算 `value <= 0`，返回 bool，表示比较结果是否小于或等于零。

标准语义参考：[cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare)。

## 函数原型

```cpp
namespace asc::std {
constexpr bool is_lteq(partial_ordering value) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待检查的 `partial_ordering` 比较结果，例如 `partial_ordering::less`。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 传入 `less`、`equivalent` 时返回 `true`，其他结果返回 `false`。 |

## 约束说明

- `weak_ordering`和`strong_ordering`可隐式转换后传入；对`partial_ordering::unordered`，本函数返回`false`。

## 调用示例

### SIMT 编程：筛选半径内的邻居

输入是各点到中心的非负平方距离。每线程检查一点，平方距离不超过平方半径时写 1，包括恰好落在边界上的点。NaN 写 0。当平方半径为 4 时，输入 `[1,4,9,NaN]`，输出 `[1,1,0,0]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

__global__ void inside_radius(const float* squared_distances, unsigned char* neighbors, unsigned count, float radius_squared)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto order = asc::std::compare_partial_order_fallback{}(squared_distances[i], radius_squared);
    neighbors[i] = asc::std::is_lteq(order);
}
```

## 关联API

- [本头文件的接口列表](asc_std_compare.md)
