# `asc::saturation_mode`

## 产品支持情况

昇腾 950PR / 950DT，BiSheng 15，`dav-3510`，SIMT 和 SIMD 标量代码。Host 无需安装 CANN。支持 C++17 和 C++20。

## 功能说明

决定溢出和无穷的处理方式。头文件为 `<asc/numeric_types>`。

## 声明

以下声明位于 `namespace asc`，省略编译属性和模板约束。

```cpp
enum class saturation_mode { none = 0, finite = 1 };
```

## 参数说明

| 名称 | 含义 |
| --- | --- |
| `none` | 默认值。溢出按目标格式处理。 |
| `finite` | INT4 收窄必须显式指定。实验版也允许 FP8、HiFloat8 和 FP4。 |

## 返回值说明

例如 −9、0、9 分别得到 INT4 −8、0、7。反向解码仅接受默认参数。

安装版浮点 `finite` 将溢出和无穷限制到同符号有限上限。`none` 下，E4M3FN 对源无穷或舍入后溢出返回规范 NaN。其他格式对有限溢出按方向返回无穷或同符号有限上限。

## 约束说明

不同格式的特殊值规则见[转换支持表](numeric_convert.md)。保留 NaN 载荷时使用位访问。

## 调用示例

把权重 `[-9, 0, 9]` 限制到 INT4 范围，每个元素写出一个字节 `[0x08, 0x00, 0x07]`。

使用一维 SIMT 网格，`count` 为逻辑元素数。输入和输出使用独立存储。

```cpp
#include <asc/numeric_types>

__global__ void clamp_weights(const asc::std::int32_t* src, asc::std::uint8_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto q = asc::numeric_convert<asc::int4,
        asc::rounding_mode::nearest_even, asc::saturation_mode::finite>(src[i]);
    dst[i] = asc::to_bits(q);
}
```

## 关联 API

[`rounding_mode`](rounding_mode.md) · [`numeric_convert`](numeric_convert.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
