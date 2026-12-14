# asc::std::inplace_vector::front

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

`asc::std::inplace_vector::front`返回首元素的引用；对象必须非空。

该接口支持Host和Device，均限于本页列出的非抛出操作。

标准语义参考：[cppreference `inplace_vector`](https://en.cppreference.com/w/cpp/header/inplace_vector)。

## 函数原型

所属类型：[`inplace_vector<T, Capacity>`](inplace_vector.md)。以下为类内声明，类型别名及模板形参由所属类提供。

### 原型1

```cpp
constexpr reference front() noexcept;
```

### 原型2

```cpp
constexpr const_reference front() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `reference` | 借用首元素的可写引用；元素须在使用期存活。 |
| 原型2 | `const_reference` | 借用首元素的只读引用；元素须在使用期存活。 |

## 约束说明

- 调用前必须非空；移除的元素会结束生命周期。

## 调用示例

每个线程处理一行 4 个候选路由分数，负数表示无效。加 1 校准后读取首个有效路由的分数，空行写 -1。 对于 [8,-1,5,7]、[-1,-1,-1,-1]、[4,0,1,-1]，结果为 [9, -1, 5]。

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_front(const int* input, int* output, unsigned count)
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
    ++scores.front();
    output[row] = result.front();
}
```

## 关联API

- [`asc::std::inplace_vector`](inplace_vector.md)
- [本头文件的接口列表](asc_std_inplace_vector.md)
