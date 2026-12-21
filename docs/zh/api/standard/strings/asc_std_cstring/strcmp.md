# asc::std::strcmp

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

头文件路径为：`<asc/std/cstring>`。

`asc::std::strcmp`按字符顺序比较两个窄字符串。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
[[nodiscard]] constexpr int strcmp(const char* left, const char* right);
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 参与比较的左侧窄字符串首地址，以空字符结尾。 |
| `right` | 输入 | 参与比较的右侧窄字符串首地址，以空字符结尾。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `int` | 返回小于零、等于零或大于零的比较结果，分别表示左侧序列小于、等于或大于右侧序列。 |

## 约束说明

- 字符串输入须为有效的非空指针，允许指向空字符串。开启库断言时检查空指针。调用方仍须保证终止字符和存储范围有效。
- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 两个输入都须在可读范围内以空字符结束。可以比较同一字符串或其后缀。首个不同字符按 unsigned char 排序，只检查结果的符号。

## 调用示例

### SIMT 编程：按完整布局名选择处理路径

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。每条记录是 8 字节槽位中的零终止布局名。只有整串相等才选择对应布局路径；未知名称写 0。输入 `["NCHW","NHWC","NCH",""]` 得到 `[1,2,0,0]`。

```cpp
#include <asc/std/cstring>

__global__ void route_tensor_layout(const char* layouts, unsigned* routes, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto layout = layouts + 8 * i;
    routes[i] = asc::std::strcmp(layout, "NCHW") == 0 ? 1u
              : asc::std::strcmp(layout, "NHWC") == 0 ? 2u : 0u;
}
```

### SIMD 编程：按块标签选择激活下界

每个完整输入块有 8 个 `float` 和一个两字节标记。控制段将标记读入零终止的局部字符数组，与 `"R+"` 比较，为该块选择下界 0 或 −1。向量函数对整块执行逐元素最大值。输入、输出均为独立的 32 字节对齐缓冲区，每块启动一个核。同一输入 `[-2,-1,0,2,…]` 遇到 `"R+"` 得到 `[0,0,0,2,…]`，其他标记得到 `[-1,-1,0,2,…]`。

```cpp
#include <asc/std/cstring>
#include "c_api/asc_simd.h"

__simd_vf__ inline void floor_tile(__ubuf__ float* tile, float floor)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_float values, minimum, result;
    asc_loadalign(values, tile);
    asc_duplicate_scalar(minimum, floor, active);
    asc_max(result, values, minimum, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void apply_tagged_floor(__gm__ float* input, __gm__ char* tags, __gm__ float* output)
{
    asc_init();
    const unsigned id = block_idx;
    const char tag[] = {tags[2 * id], tags[2 * id + 1], '\0'};
    const char relu[] = {'R', '+', '\0'};
    const float floor = asc::std::strcmp(tag, relu) == 0 ? 0.0f : -1.0f;
    __ubuf__ float tile[8];
    asc_copy_gm2ub(tile, input + 8 * id, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    floor_tile(tile, floor);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * id, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
