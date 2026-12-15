# `asc::core_count`

## 产品支持情况

昇腾 950PR / 950DT，AIV 控制侧或原型标注的 VF 上下文。

## 功能说明

返回本次启动的逻辑核数 block_num。

头文件 `<asc/hierarchy>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
unsigned core_count() noexcept;
```

## 参数说明

无。

## 返回值说明

返回本次启动的逻辑核数 block_num。

## 约束说明

core_index 和 sub_block_index 从零开始。core_count 和 sub_block_count 返回对应层级的数量。

## 调用示例

```cpp
#include <asc/hierarchy>

__global__ __vector__ void add_bias(__gm__ float* output, unsigned n, float bias)
{
    for (auto i = asc::core_index(); i < n; i += asc::core_count()) output[i] += bias;
}
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__hierarchy/core.h)
- [混合核的逻辑核与 AIV 子块](../cores.md)
