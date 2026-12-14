# asc::std::expected::has_value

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

头文件路径为：`<asc/std/expected>`。

`asc::std::expected::has_value`判断对象当前是否保存有效值。

标准语义参考：[cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected)。

## 函数原型

所属类型：[`asc::std::expected`](expected.md)。

```cpp
// asc::std::expected 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr bool has_value() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 对象保存有效值时返回`true`，否则返回`false`。 |

## 约束说明

- 所属expected<Value, Error>要求有效的非void值类型和错误对象类型；当前操作还须满足本页原型、参数和状态要求。

## 调用示例

### SIMT · 标记可进入分块计算的记录

将可取值状态写入逐记录标志表。 一维网格每线程处理一条。输入 `[[0],[4],[-1]]` 得到 `[[1],[1],[0]]`。

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_has_value(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Extent = asc::std::expected<int, unsigned>;
    const Extent extent = raw >= 0 ? Extent(raw) : Extent(asc::std::unexpect, 2u);
    output[i] = extent.has_value();
}
```

### SIMD · 按已校验的控制字段搬运分块

每条记录有 16 个整数。首字段是通道索引（0 到 3），后八个整数为载荷。向量核在控制段解析通道，合法时写出八个整数，无效时保留已有输出槽。按 32 字节对齐输入输出并按记录数启动核。

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_expected_rows(__gm__ int* records, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const int field = records[16 * row];
    using Channel = asc::std::expected<int, unsigned>;
    const Channel tag = field >= 0 && field < 4 ? Channel(field) : Channel(asc::std::unexpect, 1u);
    if (!tag.has_value()) {
        return;
    }
    __ubuf__ int payload[8];
    asc_copy_gm2ub(payload, records + 16 * row + 8, sizeof(payload));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, payload, sizeof(payload));
    asc_sync();
}
```

## 关联API

- [`asc::std::expected`](expected.md)
- [本头文件的接口列表](asc_std_expected.md)
