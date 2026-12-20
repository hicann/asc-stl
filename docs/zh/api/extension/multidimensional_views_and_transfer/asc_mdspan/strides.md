# asc::strides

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

头文件路径为：`<asc/mdspan>`。

`asc::strides`在类型中保存或编码mdspan各维步长。

## 声明

```cpp
namespace asc {
template <class OffsetType, asc::std::ptrdiff_t... StaticStrides>
class strides;
}  // namespace asc
```

## 约束说明

- 开启断言时，`stride(i)` 和 `static_stride(i)` 检查 `i < rank()`。
- 步长以元素计；构造参数数量须等于总维数或动态槽数，查询维度索引须小于rank。步长及后续索引乘加须在offset_type中可表示。


## 调用示例

以下Host示例展示具体输入、接口调用和可检查的结果。

```cpp
#include <asc/mdspan>

bool example()
{
    asc::strides<int, asc::dynamic_stride, 1> values(4);
    return values.rank() == 2 && values.rank_dynamic() == 1 && values.stride(0) == 4 && values.stride(1) == 1;
}
```

## 关联API

- [本头文件的接口列表](asc_mdspan.md)
