# `asc::core_index`

## 产品支持情况

昇腾 950PR / 950DT，AIV 控制侧或原型标注的 VF 上下文。

## 功能说明

返回本次启动中的逻辑核编号 block_idx。

头文件 `<asc/hierarchy>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
unsigned core_index() noexcept;
```

## 参数说明

无。

## 返回值说明

返回本次启动中的逻辑核编号 block_idx。

## 约束说明

core_index 和 sub_block_index 从零开始。core_count 和 sub_block_count 返回对应层级的数量。

## 调用示例

在 1:2 混合核中，每个 AIV 负责一组连续的 32 个元素。输入和输出从缓存行边界开始，各子块写入互不重叠的完整缓存行。

```cpp
#include <asc/hierarchy>
#include <c_api/asc_simd.h>

extern "C" __global__ __mix__(1, 2) void relu_tiles(__gm__ const float* input, __gm__ float* output)
{
#if defined(__NPU_ARCH__)
    if ASC_IS_AIV {
        const unsigned tile = asc::core_index() * asc::sub_block_count() + asc::sub_block_index();
        const unsigned begin = tile * 32;
        for (unsigned i = begin; i < begin + 32; ++i) {
            const float x = input[i];
            output[i] = x > 0.0f ? x : 0.0f;
        }
    }
#endif
}
```

[完整场景](../cores.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__hierarchy/core.h)
- [混合核的逻辑核与 AIV 子块](../cores.md)
