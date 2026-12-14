# asc::std::inplace_vector::const_reference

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

`asc::std::inplace_vector::const_reference`标识只读元素引用类型。

该接口支持Host和Device，均限于本页列出的非抛出操作。

标准语义参考：[cppreference `inplace_vector`](https://en.cppreference.com/w/cpp/header/inplace_vector)。

## 声明

所属类型：[`asc::std::inplace_vector`](inplace_vector.md)。

```cpp
// asc::std::inplace_vector 类内的声明节选；模板形参和其他成员由所属类提供。
using const_reference = const T&;
```

## 约束说明

- 指针、迭代器及引用借用对象内的元素存储；容器析构后不可继续使用。
- 删除或移动元素后，原位置可能不再表示原元素；以操作返回的新位置为准。

## 调用示例

每个线程处理一行 4 个候选路由分数，负数表示无效。读取首个有效路由的分数，空行写 -1。 对于 [8,-1,5,7]、[-1,-1,-1,-1]、[4,0,1,-1]，结果为 [8, -1, 4]。

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_const_reference(const int* input, int* output, unsigned count)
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
    if (scores.empty()) {
        output[row] = -1;
        return;
    }
    const Candidates& result = scores;
    Candidates::const_reference chosen = result.front();
    output[row] = chosen;
}
```

## 关联API

- [`asc::std::inplace_vector`](inplace_vector.md)
- [本头文件的接口列表](asc_std_inplace_vector.md)
