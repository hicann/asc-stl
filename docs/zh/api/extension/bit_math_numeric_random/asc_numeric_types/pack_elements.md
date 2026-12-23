# `asc::pack_elements`

## 产品支持情况

昇腾 950PR / 950DT，BiSheng 15，`dav-3510`，SIMT 和 SIMD 标量代码。Host 无需安装 CANN。支持 C++17 和 C++20。

## 功能说明

把两个四位编码合为一个字节。头文件为 `<asc/numeric_types>`。

## 声明

以下声明位于 `namespace asc`，省略编译属性和模板约束。

```cpp
template<class Packed>
constexpr Packed pack_elements(asc::std::uint8_t low, asc::std::uint8_t high) noexcept;
```

## 参数说明

| 名称 | 含义 |
| --- | --- |
| `Packed` | 仅 `int4x2`、`float4_e2m1x2` 或 `float4_e1m2x2`。 |
| `low` | 元素 0 的编码，写入位 0 到 3。 |
| `high` | 元素 1 的编码，写入位 4 到 7。 |

## 返回值说明

返回 `Packed`，编码为 `low + 16 * high`。两种 FP4 使用相同的位序，各自的数值含义由格式决定。

## 约束说明

两个输入各为 0 到 15。负权重先转换为 `int4` 再取编码。无效常量表达式无法编译。安装版在运行期终止，实验版默认不检查，开启断言后违规终止。

## 调用示例

每个线程独占一个输出字节，启动 `count / 2 + count % 2` 个有效线程，输出按同样的字节数分配。末尾缺一项时高四位补零。`[-9, 7, -1]` 饱和后写为 `[0x78, 0x0f]`。

使用一维 SIMT 网格，`count` 为逻辑元素数。输入和输出使用独立存储。

```cpp
#include <asc/numeric_types>

__global__ void pack_weights(const asc::std::int32_t* src, asc::std::uint8_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count / 2 + count % 2) {
        return;
    }
    using r = asc::rounding_mode;
    using s = asc::saturation_mode;
    const auto j = 2 * i;
    const auto low = asc::numeric_convert<asc::int4, r::nearest_even, s::finite>(src[j]);
    const asc::std::int32_t next = j + 1 < count ? src[j + 1] : 0;
    const auto high = asc::numeric_convert<asc::int4, r::nearest_even, s::finite>(next);
    dst[i] = asc::to_bits(asc::pack_elements<asc::int4x2>(asc::to_bits(low), asc::to_bits(high)));
}
```

## 关联 API

[`unpack_element`](unpack_element.md) · [`numeric_convert`](numeric_convert.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
