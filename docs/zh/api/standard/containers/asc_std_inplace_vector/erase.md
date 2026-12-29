# asc::std::erase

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

移除满足 `element == value` 的所有元素，保留其他元素的相对顺序。

## 函数原型

以下为 `asc::std` 命名空间中的简化声明，省略条件异常规格。

```cpp
template<class T, size_t Capacity, class U = T>
constexpr size_t erase(inplace_vector<T, Capacity>& values, const U& value);
```

## 参数说明

- `values` 为原地修改的固定容量容器。
- `value` 为比较值。只要比较表达式成立，参数类型可以与元素类型不同。

## 返回值说明

返回移除的元素数量。没有匹配的元素时返回 0，容器容量始终不变。

## 约束说明

- 自 C++17 起可用。需要移动保留的元素时，元素类型须支持移动赋值。
- 通过引用读取 `value`。若它引用容器内的元素，移动赋值可能改变后续比较所用的值。需要固定比较值时，先在容器外保存副本。
- 删除后，尾部销毁的元素及原尾后位置失效。保留的槽位可能已存放新的元素值。
- 在 Device 上，涉及的操作均须不抛出异常。Host 开启异常时，比较或谓词调用、结果转为布尔值以及移动赋值抛出的异常向调用方传播，已完成的移动不会回滚。

## 调用示例

### SIMT

每个线程处理一行四个路由分数，跳过负数。移除零分并输出移除数量。输入 `[8,-1,5,7]`、`[-1,-1,-1,-1]` 和 `[4,0,1,-1]` 时，分别输出 0、0 和 1。

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_free_erase(const int* input, int* output, unsigned count)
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
    output[row] = static_cast<int>(asc::std::erase(scores, 0));
}
```

## 关联API

- [`erase`](inplace_vector_erase.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [本头文件的接口列表](asc_std_inplace_vector.md)
