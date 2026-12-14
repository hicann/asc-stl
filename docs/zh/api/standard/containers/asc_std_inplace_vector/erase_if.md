# asc::std::erase_if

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

头文件路径为：`<asc/std/inplace_vector>`。

`asc::std::erase_if`当前没有接受inplace_vector的自由函数重载。本页保留原入口用于兼容性说明；可用成员[`erase_if`](inplace_vector_erase_if.md)按条件移除元素。

## 函数原型

此自由函数重载未提供。替代接口为容器的成员erase_if，其原型及条件见[成员页面](inplace_vector_erase_if.md)。

## 参数说明

本页不声明自由函数参数。示例在现有容器上调用成员erase_if。

## 返回值说明

本页不声明自由函数返回值；替代成员erase_if返回移除的元素数量。

## 约束说明

- 替代的成员`erase_if`从C++17起提供；Host和Device使用均须满足该成员的非抛出操作条件。

- 使用所链接成员的谓词、元素操作及生命周期条件；不调用不存在的自由函数。

## 调用示例

每个线程处理一行 4 个候选路由分数，负数表示无效。调用成员 erase_if 移除分数低于 5 的候选，返回保留数。 对于 [8,-1,5,7]、[-1,-1,-1,-1]、[4,0,1,-1]，结果为 [3, 0, 0]。

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_free_erase_if(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Candidates = asc::std::inplace_vector<int, 4>;
    Candidates scores;
    for (unsigned col = 0; col < 4; ++col) {
        const int score = input[4 * row + col];
        if (score >= 0) {
            scores.unchecked_push_back(score);
        }
    }
    scores.erase_if([](int s) { return s < 5; });
    output[row] = static_cast<int>(scores.size());
}
```

## 关联API

- [本头文件的接口列表](asc_std_inplace_vector.md)
