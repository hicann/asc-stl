# asc::std::inplace_vector::erase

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

`asc::std::inplace_vector::erase`按迭代器位置或半开范围删除元素，压紧后续元素，并返回删除位置后的新迭代器。

该接口支持Host和Device，均限于本页列出的非抛出操作。

标准语义参考：[cppreference `inplace_vector`](https://en.cppreference.com/w/cpp/header/inplace_vector)。

## 函数原型

所属类型：[`inplace_vector<T, Capacity>`](inplace_vector.md)。以下为类内声明，类型别名及模板形参由所属类提供。

### 原型1

```cpp
constexpr iterator erase(const_iterator position);
```

### 原型2

```cpp
constexpr iterator erase(const_iterator first, const_iterator last);
```

## 参数说明

### 原型1的参数

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `position` | 输入 | 本容器中可解引用的删除位置，不得为end()。 |

### 原型2的参数

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 删除半开范围的起点；与last构成本容器的有效有序子范围。 |
| `last` | 输入 | 删除范围尾后位置；可为end()，first==last表示不删除。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `iterator` | 返回删除位置后的元素位置；删除至末尾时为新的end()。 |
| 原型2 | `iterator` | 返回原first对应的新位置；删除至末尾时为新的end()，空范围不改变容器。 |

## 约束说明

- 单位置删除要求位置可解引用。范围删除要求两个位置都属于当前容器且顺序正确，允许 `erase(end(), end())`。开启库断言时先验证归属，再计算距离。
- position须为本容器中可解引用的位置；范围形式要求[first,last)是本容器的有效有序子范围。
- 通过移动赋值压紧后续元素并销毁尾部；旧位置可能改为其它元素，使用返回的新迭代器。
- 元素的对应构造、赋值和析构须满足非抛出使用域；constexpr声明不保证任意T和语言模式都能常量求值。

## 调用示例

每个线程处理一行 4 个候选路由分数，负数表示无效。多于一条时删除首项和第二条之后的范围，仅保留第二候选。空行写 -1。 对于 [8,-1,5,7]、[-1,-1,-1,-1]、[4,0,1,-1]，结果为 [5, -1, 0]。

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_erase(const int* input, int* output, unsigned count)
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
    if (scores.size() > 1) {
        scores.erase(scores.cbegin());
        scores.erase(scores.cbegin() + 1, scores.cend());
    }
    output[row] = scores.empty() ? -1 : scores.front();
}
```

## 关联API

- [`asc::std::inplace_vector`](inplace_vector.md)
- [本头文件的接口列表](asc_std_inplace_vector.md)
