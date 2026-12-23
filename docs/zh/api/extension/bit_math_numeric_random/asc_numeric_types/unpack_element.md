# `asc::unpack_element`

## 产品支持情况

昇腾 950PR / 950DT，BiSheng 15，`dav-3510`，SIMT 和 SIMD 标量代码。Host 无需安装 CANN。支持 C++17 和 C++20。

## 功能说明

从打包字节取出一个四位编码。头文件为 `<asc/numeric_types>`。

## 声明

以下声明位于 `namespace asc`，省略编译属性和模板约束。

```cpp
template<class Packed>
constexpr asc::std::uint8_t unpack_element(Packed value, unsigned index) noexcept;
```

## 参数说明

| 名称 | 含义 |
| --- | --- |
| `Packed` | 仅 `int4x2`、`float4_e2m1x2` 或 `float4_e1m2x2`。 |
| `value` | 已打包的对象，由它推导 `Packed`。 |
| `index` | 0 取低四位，1 取高四位。 |

## 返回值说明

返回零扩展的 `asc::std::uint8_t`，范围为 0 到 15。例如 `0x78` 的低四位返回 8，按 `int4` 解码才得到 −8。

## 约束说明

索引只允许 0 和 1。无效常量表达式无法编译。安装版在运行期终止，实验版默认不检查，开启断言后违规终止。

## 调用示例

按原始权重个数解包。输入 `[0x78, 0x0f]` 和 `count = 3`，输出 `[-8, 7, -1]`，不读取填充位作为权重。

使用一维 SIMT 网格，`count` 为逻辑元素数。输入和输出使用独立存储。

```cpp
#include <asc/numeric_types>

__global__ void restore_weights(const asc::std::uint8_t* src, asc::std::int32_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto pair = asc::from_bits<asc::int4x2>(src[i / 2]);
    const auto code = asc::unpack_element(pair, i % 2);
    dst[i] = asc::numeric_convert<asc::std::int32_t>(asc::from_bits<asc::int4>(code));
}
```

## 关联 API

[`pack_elements`](pack_elements.md) · [`from_bits`](from_bits.md) · [`numeric_convert`](numeric_convert.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
