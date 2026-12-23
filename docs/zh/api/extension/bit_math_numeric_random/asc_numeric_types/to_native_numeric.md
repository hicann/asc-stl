# `asc::to_native_numeric`

## 产品支持情况

昇腾 950PR / 950DT，BiSheng 15，`dav-3510`，SIMT 和 SIMD 标量代码。支持 C++17 和 C++20。

## 功能说明

将包装值按位交给同格式原生类型。头文件为 `<asc/numeric_types>`。

## 声明

以下声明位于 `namespace asc`，省略编译属性和模板约束。

```cpp
template<class T>
native_numeric_t<T> to_native_numeric(T value) noexcept;
```

## 参数说明

| 名称 | 含义 |
| --- | --- |
| `T` | [格式表](asc_numeric_types.md)中的无 cv/ref 包装类型。 |
| `value` | 按值传入包装对象，由它推导 `T`。 |

## 返回值说明

返回 `native_numeric_t<T>`，包括负零和 NaN 载荷在内的编码均保留。

## 约束说明

仅当 `numeric_format_traits<T>::has_native_type` 为 `true` 时可用。纯 Host 无映射，`int4` 始终无映射，`int4x2` 仅在 SIMD 下登记。转换单个值，不要把包装数组指针强制转换为原生数组指针。

## 调用示例

为下一步原生计算准备 `half` 数组。`0x8000` 写为负零。

使用一维 SIMT 网格，`count` 为逻辑元素数。输入和输出使用独立存储。

```cpp
#include <asc/numeric_types>

__global__ void load_half(const asc::std::uint16_t* src, half* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto x = asc::from_bits<asc::float16>(src[i]);
    dst[i] = asc::to_native_numeric(x);
}
```

## 关联 API

[`native_numeric_t`](native_numeric_t.md) · [`from_native_numeric`](from_native_numeric.md) · [`from_bits`](from_bits.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
