# 混合核的逻辑核与 AIV 子块

## 产品支持情况

- Ascend 950PR、950DT 系列。

## 功能说明

头文件为 `<asc/hierarchy>`。在控制段读取逻辑核组编号，以及当前 AIV 子块在组内的编号。

## 函数原型

```cpp
namespace asc {
unsigned int sub_block_count() noexcept;
unsigned int sub_block_index() noexcept;
unsigned core_count() noexcept;
unsigned core_index() noexcept;
}  // namespace asc
```

## 参数说明

无参数。

## 返回值说明

core_index 和 sub_block_index 从零开始。core_count 和 sub_block_count 返回对应层级的数量。

## 约束说明

逻辑核组编号与数量取自 `block_idx` 和 `block_num`。AIV 通过 `asc_get_sub_block_id()` 和 `asc_get_sub_block_num()` 查询组内位置，AIC 对应位置 0、数量 1。

以下示例使用每个逻辑核组含 1 个 AIC 和 2 个 AIV 的混合核配置。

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

**预期结果**　启动两个逻辑核组时，四个 AIV 共处理 128 个元素。输入为 −64 到 63 时，输出的前 65 项为 0，后续为 1 到 63。

## 关联API

- [昇腾子块编号](https://asc.gitcode.com/api/SIMD-API/c_api/utils/sys_var/asc_get_sub_block_id.html)
- [昇腾子块数量](https://asc.gitcode.com/api/SIMD-API/c_api/utils/sys_var/asc_get_sub_block_num.html)
- [本头文件的接口列表](../device_apis.md)

## 逐项 API 参考

- [`core_count`](api/core_count.md)
- [`core_index`](api/core_index.md)
- [`sub_block_count`](../sub_block_count.md)
- [`sub_block_index`](../sub_block_index.md)
