# asc::std::in_place_index_t::in_place_index_t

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

头文件路径为：`<asc/std/utility>`。

`asc::std::in_place_index_t::in_place_index_t`按本页所列构造形态初始化`in_place_index_t`对象。

标准语义参考：[cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility)。

## 函数原型

```cpp
in_place_index_t();
```

## 参数说明

无参数。

## 返回值说明

无返回值。

## 约束说明

- 提供完整的标准形式。

## 调用示例

### SIMT · 按分支索引构造尺度

使用公开构造标签确定浮点分支。将输入编码除以二，读取原位构造的尺度。 一维网格每线程处理一条。输入 `[[2],[8]]` 得到 `[[1],[4]]`。

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>
#include <asc/std/variant>

__global__ void tile_utility_in_place_index_t_in_place_index_t(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    const asc::std::variant<int, float> scale(asc::std::in_place_index_t<1>{}, static_cast<float>(raw) * 0.5f);
    output[i] = static_cast<int>(asc::std::get<float>(scale));
}
```

## 关联API

- [本头文件的接口列表](asc_std_utility.md)
