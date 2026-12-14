# asc::std::ranges::dangling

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

头文件路径为：`<asc/std/ranges>`。

`asc::std::ranges::dangling`标记临时范围的不可借用结果或提供视图适配辅助能力。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 声明

```cpp
namespace asc::std::ranges {
struct dangling;
} // namespace asc::std::ranges
```

## 约束说明

- 支持数组和用户范围，不支持仅由花括号构成的initializer_list表达式。

## 调用示例

### SIMT 编程：在借用存储中保留有效迭代器

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 取第一个正样本，空行和未命中均写 0。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 2。

```cpp
#include <asc/std/ranges>
#include <asc/std/algorithm>
#include <asc/std/type_traits>
#include <asc/std/array>

namespace row_dangling {
struct Positive { CANN_ASC_STL_API bool operator()(int v) const { return v > 0; } };

CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row view(data, data + length);
    using Temporary = asc::std::array<int, 2>;
    using Miss = decltype(asc::std::ranges::find_if(Temporary{}, Positive{}));
    static_assert(asc::std::is_same_v<Miss, asc::std::ranges::dangling>);
    const auto found = asc::std::ranges::find_if(view, Positive{});
    return found == view.end() ? 0 : *found;
}
}

__global__ void process_dangling(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_dangling::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
