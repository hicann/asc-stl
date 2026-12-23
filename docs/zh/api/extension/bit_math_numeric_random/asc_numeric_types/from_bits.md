# `asc::from_bits`

## 产品支持情况

昇腾 950PR / 950DT，BiSheng 15，`dav-3510`，SIMT 和 SIMD 标量代码。Host 无需安装 CANN。支持 C++17 和 C++20。

## 功能说明

从已有编码构造包装对象。头文件为 `<asc/numeric_types>`。

## 声明

以下声明位于 `namespace asc`，省略编译属性和模板约束。

```cpp
template<class T>
constexpr T from_bits(typename numeric_format_traits<T>::storage_type bits) noexcept;
```

## 参数说明

| 名称 | 含义 |
| --- | --- |
| `T` | [格式表](asc_numeric_types.md)中的无 cv/ref 包装类型。 |
| `bits` | FP16 和 BF16 使用 `asc::std::uint16_t`，其余使用 `asc::std::uint8_t`。打包类型传整个字节。 |

## 返回值说明

返回 `T`，保留原始位，包括 NaN 的符号和载荷。例如 `from_bits<float16>(1)` 得到最小正次正规数，数值 1 的编码为 `0x3c00`。

## 约束说明

`int4` 只接受 0 到 15。宽整数必须在收窄为形参类型前检查，函数看不到已丢弃的高位。无效常量表达式无法编译。安装版在运行期终止，实验版默认不检查，开启断言后违规终止。 实验版的两种单元素 FP4 也只接受 0 到 15。

## 调用示例

从存储中读取 FP16 编码，在 `float` 中做缩放。输入 `0x3e00`，`scale = 2`，输出 `3.0f`。

使用一维 SIMT 网格，`count` 为逻辑元素数。输入和输出使用独立存储。

```cpp
#include <asc/numeric_types>

__global__ void rescale_fp16(const asc::std::uint16_t* src, float* dst, float scale, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto x = asc::from_bits<asc::float16>(src[i]);
    dst[i] = asc::numeric_convert<float>(x) * scale;
}
```

## 关联 API

[`to_bits`](to_bits.md) · [`numeric_convert`](numeric_convert.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
