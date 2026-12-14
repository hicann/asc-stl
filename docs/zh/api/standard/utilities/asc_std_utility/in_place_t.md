# asc::std::in_place_t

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

`asc::std::in_place_t`标记在现有存储中原位构造对象。

标准语义参考：[cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility)。

## 声明

```cpp
namespace asc::std {
struct in_place_t;
} // namespace asc::std
```

## 约束说明

- 提供完整的标准形式。

## 调用示例

### SIMT · 直接构造工作区长度

使用原位构造标签，将每个输入长度直接保存到 optional 的载荷中。 一维网格每线程处理一条。输入 `[[2],[8]]` 得到 `[[2],[8]]`。

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>
#include <asc/std/optional>

__global__ void tile_utility_in_place_t(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    constexpr asc::std::in_place_t tag{};
    const asc::std::optional<int> extent(tag, raw);
    output[i] = *extent;
}
```

## 关联API

- [本头文件的接口列表](asc_std_utility.md)
