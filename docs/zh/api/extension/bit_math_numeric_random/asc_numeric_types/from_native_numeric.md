# `asc::from_native_numeric`

## 产品支持情况

昇腾 950PR / 950DT，BiSheng 15，`dav-3510`，SIMT 和 SIMD 标量代码。支持 C++17 和 C++20。

## 功能说明

将原生值按位读为同格式包装对象。头文件为 `<asc/numeric_types>`。

## 声明

以下声明位于 `namespace asc`，省略编译属性和模板约束。

```cpp
template<class T>
T from_native_numeric(const native_numeric_t<T>& value) noexcept;
```

## 参数说明

| 名称 | 含义 |
| --- | --- |
| `T` | 显式指定目标包装类型，例如 `asc::float16`。不能从嵌套类型别名反推出 `T`。 |
| `value` | 对应原生对象的常量引用，函数不修改输入。 |

## 返回值说明

按值返回 `T`。例如读取 `half` 后先得到 `float16`，继续调用 `numeric_convert<float>` 才得到可计算的 `float`。

## 约束说明

仅当 `numeric_format_traits<T>::has_native_type` 为 `true` 时可用。纯 Host 无映射，`int4` 始终无映射，`int4x2` 仅在 SIMD 下登记。

## 调用示例

将原生 `half` 激活值展开为 `float`。原生编码 `0x3e00` 对应输出 `1.5f`。

使用一维 SIMT 网格，`count` 为逻辑元素数。输入和输出使用独立存储。

```cpp
#include <asc/numeric_types>

__global__ void expand_half(const half* src, float* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto x = asc::from_native_numeric<asc::float16>(src[i]);
    dst[i] = asc::numeric_convert<float>(x);
}
```

## 关联 API

[`native_numeric_t`](native_numeric_t.md) · [`to_native_numeric`](to_native_numeric.md) · [`numeric_convert`](numeric_convert.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
