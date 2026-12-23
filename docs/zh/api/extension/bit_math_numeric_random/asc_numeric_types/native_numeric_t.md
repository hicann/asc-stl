# `asc::native_numeric_t`

## 产品支持情况

昇腾 950PR / 950DT，BiSheng 15，`dav-3510`，SIMT 和 SIMD 标量代码。支持 C++17 和 C++20。

## 功能说明

取得与包装对象编码相同的原生类型。头文件为 `<asc/numeric_types>`。

## 声明

以下声明位于 `namespace asc`，省略编译属性和模板约束。

```cpp
template<class T>
using native_numeric_t = typename numeric_format_traits<T>::native_type;
```

## 参数说明

| 名称 | 含义 |
| --- | --- |
| `T` | [格式表](asc_numeric_types.md)中的无 cv/ref 包装类型。 |

## 返回值说明

别名指向[格式表](asc_numeric_types.md)的原生类型列。`native_numeric_t<float16>` 对应 `half`。

## 约束说明

仅当 `numeric_format_traits<T>::has_native_type` 为 `true` 时可用。纯 Host 无映射，`int4` 始终无映射，`int4x2` 仅在 SIMD 下登记。核函数声明还会由 Host 编译。可在形参中直接用 `half*`，将依赖设备映射的别名放在核函数体内。

## 调用示例

将原生 FP16 缓冲区序列化，输入 NaN 编码 `0x7e15`，输出仍为 `0x7e15`。

使用一维 SIMT 网格，`count` 为逻辑元素数。输入和输出使用独立存储。

```cpp
#include <asc/numeric_types>

__global__ void serialize_half(const half* src,
    asc::std::uint16_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::native_numeric_t<asc::float16> value = src[i];
    const auto x = asc::from_native_numeric<asc::float16>(value);
    dst[i] = asc::to_bits(x);
}
```

## 关联 API

[`numeric_format_traits`](numeric_format_traits.md) · [`from_native_numeric`](from_native_numeric.md) · [`to_native_numeric`](to_native_numeric.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
