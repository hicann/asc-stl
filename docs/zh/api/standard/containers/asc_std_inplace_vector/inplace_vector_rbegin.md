# asc::std::inplace_vector::rbegin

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

头文件路径为 `<asc/std/inplace_vector>`。

返回反向遍历的起点。容器非空时，解引用可访问最后一个元素。

## 函数原型

所属类型为 [`asc::std::inplace_vector`](inplace_vector.md)。

```cpp
constexpr reverse_iterator rbegin() noexcept;
constexpr const_reverse_iterator rbegin() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

返回以 `end()` 为基准的反向迭代器。非 const 重载返回可写迭代器，const 重载返回只读迭代器。

## 约束说明

- 自 C++17 起可用于 Host 和 Device。反向起点和终点在空容器中相等。
- 不能解引用反向终点。迭代器借用容器的存储。当基准位置失效时，需要重新取得迭代器。

## 调用示例

### SIMT

每个线程处理一行四个路由分数，跳过负数。从后向前寻找第一个正分数。没有正分数时输出 0。输入 `[8,-1,5,7]`、`[-1,-1,-1,-1]` 和 `[4,0,1,-1]` 时，分别输出 7、0 和 1。

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_rbegin(const int* input, int* output, unsigned count)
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
    auto it = scores.rbegin();
    int selected = 0;
    for (; it != scores.rend(); ++it) {
        if (*it > 0) {
            selected = *it;
            break;
        }
    }
    output[row] = selected;
}
```

## 关联API

- [`rend`](inplace_vector_rend.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [本头文件的接口列表](asc_std_inplace_vector.md)
