# asc::std::shuffle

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

`asc::std::shuffle`使用调用方提供的随机引擎重排范围；在调用者所在执行主体内顺序执行。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

```cpp
namespace asc::std {
template <class RandomAccessIterator, class UniformRandomNumberGenerator>
void shuffle(RandomAccessIterator first, RandomAccessIterator last, UniformRandomNumberGenerator&& g);
}  // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `RandomAccessIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `UniformRandomNumberGenerator` | 提供随机无符号整数的均匀随机位生成器类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `g` | 输入/输出 | 提供“使用调用方提供的随机引擎重排范围”使用的对象引用；被引用对象须在调用期间有效。 |

## 返回值说明

无返回值。

## 约束说明

- 两个端点须属于同一序列。开启库断言时检查 `last - first >= 0`，允许空区间。
- 随机数引擎由调用方提供，并且必须满足URBG要求。
- 本函数原地重排元素，无返回值。

## 调用示例

### SIMT · 生成局部通道的随机访问顺序

将四个通道暂存在本地，用记录索引初始化引擎后打乱顺序。输出保留原来的四个通道号及其出现次数。 输入 `[2,7,9,11]` 时，输出来自这些通道；具体结果取决于引擎和标准库实现。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>
#include <asc/std/random>

__global__ void schedule_shuffle(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int order[4] = {row[0], row[1], row[2], row[3]};
    asc::std::minstd_rand engine(static_cast<unsigned>(i) + 1u);
    asc::std::shuffle(order, order + 4, engine);
    asc::std::copy_n(order, 4, output + 4 * i);
}
```

## 关联API

- [本头文件的接口列表](asc_std_algorithm.md)
