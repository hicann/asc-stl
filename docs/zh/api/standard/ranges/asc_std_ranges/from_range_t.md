# asc::std::from_range_t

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

`asc::std::from_range_t`是标识“从范围构造”重载的空标签类型；对应常量是`asc::std::from_range`。它不表示悬垂结果，也不保存或取得范围所有权。

## 声明

```cpp
namespace asc::std {
struct from_range_t;
} // namespace asc::std
```

## 约束说明

- 仅作为构造函数或函数重载的标签；具体类型是否有接收此标签的构造函数须查看该类型接口。
- 构造标签不开始遍历，不保存元素地址，也不延长范围的生命周期。

## 调用示例

### SIMT 编程：从有效输入区间构造一阶矩

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 按视图遍历顺序，从 1 开始给样本加权求和。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 -10。

```cpp
#include <asc/std/ranges>

namespace row_from_range_t {
struct RowMoment {
    int result = 0;
    template<class R>
    CANN_ASC_STL_API RowMoment(asc::std::from_range_t, R&& row)
    {
        int weight = 1;
        for (int value : row) {
            result += weight++ * value;
        }
    }
};

CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::subrange<int*> view(data, data + length);
    return RowMoment(asc::std::from_range_t{}, view).result;
}
}

__global__ void process_from_range_t(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_from_range_t::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
