# asc::std::monostate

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

头文件路径为：`<asc/std/variant>`。

`asc::std::monostate`提供可默认构造且可比较的空备选类型。

标准语义参考：[cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant)。

## 声明

```cpp
namespace asc::std {
struct monostate;
} // namespace asc::std
```

## 约束说明

- Device侧备选类型以及所选构造、赋值和交换操作必须不抛出异常。

## 调用示例

### SIMT · 表示尚未初始化的字段

把 monostate 放在首项作为空配置，正参数才激活数值分支。 一维网格每线程处理一条。输入 `[[0],[4]]` 得到 `[[-1],[4]]`。

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_monostate(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    asc::std::variant<asc::std::monostate, int> parameter;
    if (raw > 0) {
        parameter.emplace<1>(raw);
    }
    output[i] = asc::std::holds_alternative<asc::std::monostate>(parameter) ? -1 : asc::std::get<1>(parameter);
}
```

## 关联API

- [本头文件的接口列表](asc_std_variant.md)
