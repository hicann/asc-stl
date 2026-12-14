# asc::std::ranges::for_each_n_result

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

`asc::std::ranges::for_each_n_result<Iter, Func>`从C++17起是`in_fun_result<Iter, Func>`的别名。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 声明

```cpp
namespace asc::std::ranges {
template <class Iter, class Func>
using for_each_n_result = in_fun_result<Iter, Func>;
}  // namespace asc::std::ranges
```

## 约束说明

- 遵循该接口声明对应的类型和前置条件。
- 调用方必须保证实参取值、对象生命周期、地址空间及可用位置有效。

## 调用示例

### SIMT · 取得已消费的通道数和累积值

函数对象累积已处理的通道值。从结果结构同时读取输入终点与函数对象中的和。一维网格每线程处理一行。输入行 `[4, 0, 2, 4], [1, 3, 2, 1]` 的结果为 `[2, 4], [2, 4]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void consume_for_each_n_result(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int values[4] = {row[0], row[1], row[2], row[3]};
    struct Sum {
        int total = 0;
        CANN_ASC_STL_API void operator()(int x) { total += x; }
    };
    const asc::std::ranges::for_each_n_result<int*, Sum> reduced =
        asc::std::ranges::for_each_n(values, 2, Sum{});
    output[2 * i] = static_cast<int>(reduced.in - values);
    output[2 * i + 1] = reduced.fun.total;
}
```

## 关联API

- [本头文件的接口列表](asc_std_algorithm.md)
