# assert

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

头文件为 `<asc/std/cassert>`。

`assert(expression)` 检查一个可作为布尔条件使用的表达式。启用断言后，条件为真时继续执行。条件为假时，Host 按系统 `<assert.h>` 的规定报告断言失败并中止进程，设备上则停止当前 Kernel。

## 声明

这个宏接收一个条件表达式，结果类型为 `void`。调用形式如下。

```cpp
assert(expression)
```

## 约束说明

每次包含 `<asc/std/cassert>` 时，宏定义都取决于当时是否已定义 `NDEBUG`。调整 `NDEBUG` 后重新包含此头文件，后续的 `assert` 调用就会采用新设置。启用断言时，条件只求值一次。定义 `NDEBUG` 时，条件完全跳过。把正常计算所需的赋值和函数调用放在断言外；如果条件中含有顶层逗号，用括号将整个条件括起。

## 调用示例

### SIMD 编程 · 搬运带行间距的特征图

输入每行有 8 个有效 `float`，行首之间相隔 `stride` 个元素。输入和输出均从 32 字节对齐地址开始，启动的核数等于行数。每个核在控制段检查行间距是否至少为 8 且是 8 的倍数，再用 `asc_copy_gm2ub` 和 `asc_copy_ub2gm` 把本行写入紧凑输出。

```cpp
#include <asc/std/cassert>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void pack_rows(__gm__ float* src, __gm__ float* dst, unsigned stride)
{
    constexpr unsigned width = 8;
    const bool valid_stride = stride >= width && stride % width == 0;
    assert(valid_stride);
    if (!valid_stride) {
        return;
    }

    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    __ubuf__ float tile[width];
    asc_copy_gm2ub(tile, src + row * stride, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(dst + row * width, tile, sizeof(tile));
    asc_sync();
}
```

假设有两行，`stride = 16`，行首的 8 个值分别为 `0…7` 和 `16…23`，输出就是 `[0…7, 16…23]`。调试时错误的间距会触发断言。定义 `NDEBUG` 后，后面的条件分支仍会在搬运前返回。

### SIMT 编程 · 按索引收集特征值

输入 `features` 有 `feature_count` 个 `float`，`indices` 和独立的 `output` 各有 `count` 个元素。启动至少 `count` 个一维线程，每个线程检查一个索引。断言用来定位上游产生的无效索引。

```cpp
#include <asc/std/cassert>
#include <asc/std/cstddef>

__global__ void gather_features(const float* features, const unsigned* indices,
                                float* output, unsigned feature_count, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned index = indices[i];
    assert(index < feature_count);
    output[i] = index < feature_count ? features[index] : 0.0f;
}
```

当 `features = [0.5, 2, 4]`、`indices = [2, 0]` 时，输出为 `[4, 0.5]`。若索引为 3，启用断言时 Kernel 失败。定义 `NDEBUG` 后，该位置写 0，且不会读取 `features[3]`。

## 关联API

- [本头文件的接口列表](asc_std_cassert.md)
