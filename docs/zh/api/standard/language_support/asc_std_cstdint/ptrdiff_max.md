# PTRDIFF_MAX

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

头文件路径为：`<asc/std/cstdint>`。

`PTRDIFF_MAX`给出 `ptrdiff_t` 的可表示上限，以整数常量表达式提供。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

`<asc/std/cstdint>` 通过系统头 `<stdint.h>` 提供 `PTRDIFF_MAX`。

## 约束说明

指针差以数组元素为单位。即使两个指针属于同一数组，差值也必须在 `PTRDIFF_MIN` 到 `PTRDIFF_MAX` 之间。

## 调用示例

### SIMT 编程：检查元素间距

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。将非负的元素间距元数据转为 `ptrdiff_t`，供后续区间算法使用。仅当距离至多为 `PTRDIFF_MAX` 时转换，否则写 −1。对 `[0,PTRDIFF_MAX,UINT64_MAX]`，950PR 输出 `[0,PTRDIFF_MAX,-1]`。这里不执行指针减法。

```cpp
#include <asc/std/cstdint>
#include <asc/std/cstddef>

__global__ void check_element_distances(const asc::std::uint64_t* distances, asc::std::ptrdiff_t* signed_distances, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto distance = distances[i];
    signed_distances[i] = distance <= static_cast<asc::std::uintmax_t>(PTRDIFF_MAX)
                        ? static_cast<asc::std::ptrdiff_t>(distance) : -1;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
