# `asc::numeric_format_traits`

## 产品支持情况

昇腾 950PR / 950DT，BiSheng 15，`dav-3510`，SIMT 和 SIMD 标量代码。Host 无需安装 CANN。支持 C++17 和 C++20。

## 功能说明

按包装类型查询格式、存储布局和原生类型。头文件为 `<asc/numeric_types>`。

## 声明

以下声明位于 `namespace asc`，省略编译属性和模板约束。

```cpp
template<class T> struct numeric_format_traits;
enum class numeric_format {
    fp16 = 0, bf16 = 1, fp8_e4m3fn = 2, fp8_e5m2 = 3, fp8_e8m0 = 4,
    hif8 = 5, fp4_e2m1x2 = 6, fp4_e1m2x2 = 7, int4x2 = 8, int4 = 9
};
```

## 参数说明

| 名称 | 含义 |
| --- | --- |
| `T` | [格式表](asc_numeric_types.md)中的无 cv/ref 包装类型。 |
| `format` | `numeric_format` 枚举值，标识具体编码。 |
| `storage_type` | 保存整个对象编码的无符号整数类型。 |
| `bits` | 一个逻辑元素的位数。 |
| `storage_bits` | 一个对象占用的总位数。 |
| `lanes` | 每个对象的逻辑元素数，单元素为 1，双元素为 2。 |
| `has_native_type` | 当前编译目标是否登记了原生映射。 |
| `native_type` | 仅映射可用时存在。 |

## 返回值说明

成员在编译期可用。`int4` 的 `bits / storage_bits / lanes` 为 `4 / 8 / 1`，`int4x2` 为 `4 / 8 / 2`。

## 约束说明

实验版还提供 `fp4_e2m1 = 10` 和 `fp4_e1m2 = 11`，均为单元素。成对格式只提供位打包，数值转换能力见[支持表](numeric_convert.md)。

## 调用示例

用 `lanes` 从逻辑下标算出字节位置和分量编号。输入 `[0x72, 0x06]` 和 `count = 3`，输出 E2M1 编码 `[2, 7, 6]`。

使用一维 SIMT 网格，`count` 为逻辑元素数。输入和输出使用独立存储。

```cpp
#include <asc/numeric_types>

__global__ void split_fp4(const asc::std::uint8_t* src, asc::std::uint8_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using pair = asc::float4_e2m1x2;
    constexpr unsigned lanes = asc::numeric_format_traits<pair>::lanes;
    const auto packed = asc::from_bits<pair>(src[i / lanes]);
    dst[i] = asc::unpack_element(packed, i % lanes);
}
```

## 关联 API

[`native_numeric_t`](native_numeric_t.md) · [`is_numeric_conversion_supported_v`](is_numeric_conversion_supported_v.md) · [`unpack_element`](unpack_element.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
