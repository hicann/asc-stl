# `asc::to_bits`

## 产品支持情况

昇腾 950PR / 950DT，BiSheng 15，`dav-3510`，SIMT 和 SIMD 标量代码。Host 无需安装 CANN。支持 C++17 和 C++20。

## 功能说明

读取完整的无符号存储编码。头文件为 `<asc/numeric_types>`。

## 声明

以下声明位于 `namespace asc`，省略编译属性和模板约束。

```cpp
template<class T>
constexpr typename numeric_format_traits<T>::storage_type to_bits(T value) noexcept;
```

## 参数说明

| 名称 | 含义 |
| --- | --- |
| `T` | [格式表](asc_numeric_types.md)中的无 cv/ref 包装类型。 |
| `value` | 按值传入已初始化的包装对象，由它推导 `T`。 |

## 返回值说明

FP16、BF16 返回 `asc::std::uint16_t`，其他类型返回 `asc::std::uint8_t`。`int4` 的高四位为零，`int4x2` 返回两个元素共用的字节。

## 约束说明

不做舍入或符号扩展。跨平台写入两字节编码时另行约定字节序。

## 调用示例

把激活值按 BF16 写回。`1.5f` 先经数值转换，再保存为 `0x3fc0`。

使用一维 SIMT 网格，`count` 为逻辑元素数。输入和输出使用独立存储。

```cpp
#include <asc/numeric_types>

__global__ void save_bf16(const float* src, asc::std::uint16_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto x = asc::numeric_convert<asc::bfloat16>(src[i]);
    dst[i] = asc::to_bits(x);
}
```

## 关联 API

[`from_bits`](from_bits.md) · [`unpack_element`](unpack_element.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
