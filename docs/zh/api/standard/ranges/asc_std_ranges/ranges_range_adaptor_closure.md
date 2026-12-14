# asc::std::ranges::range_adaptor_closure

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

`asc::std::ranges::range_adaptor_closure<Derived>`是自定义范围适配闭包的CRTP基类，使可调用对象参与范围管道及闭包组合。它不表示悬垂结果。

## 声明

公开CRTP基类只有一个模板参数Derived；用于把自定义可调用对象声明为范围适配闭包。

```cpp
namespace asc::std::ranges {
template<class Derived>
class range_adaptor_closure;
}
```

## 约束说明

- Derived须为不带cv限定的类类型，并以自身类型公开派生自本基类；本基类在C++17和C++20均可使用。
- 只有相应闭包调用表达式有效时，范围与闭包的管道以及闭包之间的组合才参与重载。

## 调用示例

### SIMT 编程：组合有效窗口的截取步骤

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 按视图遍历顺序，从 1 开始给样本加权求和。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 -8。

```cpp
#include <asc/std/ranges>
#include <asc/std/utility>

namespace row_range_adaptor_closure {
struct FirstTwo : asc::std::ranges::range_adaptor_closure<FirstTwo> {
    template<class R>
    CANN_ASC_STL_API auto operator()(R&& range) const
    {
        return asc::std::ranges::views::take(asc::std::forward<R>(range), 2);
    }
};

CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    auto row = asc::std::ranges::subrange<int*>(data, data + length);
    auto view = row | asc::std::ranges::views::drop(1) | FirstTwo{};
    int result = 0;
    int weight = 1;
    auto it = view.begin();
    const auto stop = view.end();
    for (; it != stop; ++it) {
        result += weight++ * *it;
    }
    return result;
}
}

__global__ void process_range_adaptor_closure(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_range_adaptor_closure::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
