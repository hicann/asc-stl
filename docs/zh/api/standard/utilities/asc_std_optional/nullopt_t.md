# asc::std::nullopt_t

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

头文件路径为：`<asc/std/optional>`。

`asc::std::nullopt_t`标记optional不保存有效值的状态。

标准语义参考：[cppreference `optional`](https://en.cppreference.com/w/cpp/header/optional)。

## 声明

```cpp
namespace asc::std {
struct nullopt_t;
} // namespace asc::std
```

## 约束说明

- T必须是普通的非引用对象类型。
- Host遵循有效的C++17操作。
- Device侧构造、赋值、调用和交换所依赖的操作必须不抛出异常。

## 调用示例

### SIMT · 传递清除配置的标记

每条记录提供一个非负的工作参数；输出保存本次配置操作后的结果。 一维网格每线程处理一条。输入 `[[0],[4],[8]]` 得到 `[[-1],[4],[8]]`。

```cpp
#include <asc/std/optional>
#include <asc/std/cstddef>

__global__ void tile_optional_nullopt_t(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    const asc::std::nullopt_t clear = asc::std::nullopt;
    asc::std::optional<int> configuration(raw);
    if (raw == 0) {
        configuration = clear;
    }
    output[i] = configuration.value_or(-1);
}
```

## 关联API

- [本头文件的接口列表](asc_std_optional.md)
