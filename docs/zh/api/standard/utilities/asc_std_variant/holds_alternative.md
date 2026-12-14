# asc::std::holds_alternative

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

`asc::std::holds_alternative`判断当前活动备选项是否为指定唯一类型。

标准语义参考：[cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant)。

## 函数原型

```cpp
namespace asc::std {
template<class T, class ...Types> [[nodiscard]] constexpr bool holds_alternative(const variant<Types...>& value) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 待检测的备选项类型；须在Types... 中恰好出现一次。 |
| `Types` | variant的备选项类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 被检测的variant对象；判断其当前活动备选项是否为T。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 条件成立时返回`true`，否则返回`false`。 |

## 约束说明

- 对象没有活动备选项时返回`false`。

- Device侧备选类型以及所选构造、赋值和交换操作必须不抛出异常。

## 调用示例

### SIMT · 检查当前参数是否为浮点尺度

原始值为负时用整型保存错误状态，其余值走浮点尺度分支。 一维网格每线程处理一条。输入 `[[-1],[0],[6]]` 得到 `[[0],[1],[1]]`。

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_holds_alternative(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    asc::std::variant<int, float> parameter(raw);
    if (raw >= 0) {
        parameter.emplace<1>(static_cast<float>(raw));
    }
    output[i] = asc::std::holds_alternative<float>(parameter);
}
```

### SIMD · 按已校验的控制字段搬运分块

每条记录有 16 个整数。首字段是通道索引（0 到 3），后八个整数为载荷。向量核在控制段解析通道，合法时写出八个整数，无效时保留已有输出槽。按 32 字节对齐输入输出并按记录数启动核。

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_active_variant(__gm__ int* records, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const int field = records[16 * row];
    asc::std::variant<asc::std::monostate, int> channel;
    if (field >= 0 && field < 4) {
        channel.emplace<1>(field);
    }
    if (!asc::std::holds_alternative<int>(channel)) {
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

- [本头文件的接口列表](asc_std_variant.md)
