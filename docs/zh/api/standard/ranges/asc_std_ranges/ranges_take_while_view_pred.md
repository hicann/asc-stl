# asc::std::ranges::take_while_view::pred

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

`asc::std::ranges::take_while_view::pred`返回当前视图保存的谓词对象。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 函数原型

所属类型：[`asc::std::ranges::take_while_view`](ranges_take_while_view.md)。

```cpp
// asc::std::ranges::take_while_view 类内的声明节选；模板形参和其他成员由所属类提供。
[[nodiscard]] constexpr const Pred& pred() const;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `const Pred &` | 返回当前视图保存的谓词对象。 |

## 约束说明

- 视图的元素访问与迭代不额外分配存储；底层范围的生命周期须覆盖所有借用视图的使用。

## 调用示例

### SIMT 编程：读取零终止的有效采样

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 遍历原行，统计满足视图谓词的样本数。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 2。

```cpp
#include <asc/std/ranges>

namespace row_take_while_view_pred {
struct Operation {
    CANN_ASC_STL_API bool operator()(int value) const { return value != 0; }
};

CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row row(data, data + length);
    Operation operation{};
    asc::std::ranges::take_while_view<Row, Operation> view(row, operation);
    int marked = 0;
    for (unsigned i = 0; i < length; ++i) {
        marked += view.pred()(data[i]) ? 1 : 0;
    }
    return marked;
}
}

__global__ void process_take_while_view_pred(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_take_while_view_pred::reduce(data, requested < 4 ? requested : 4);
}
```

## 关联API

- [`asc::std::ranges::take_while_view`](ranges_take_while_view.md)
- [本头文件的接口列表](asc_std_ranges.md)
