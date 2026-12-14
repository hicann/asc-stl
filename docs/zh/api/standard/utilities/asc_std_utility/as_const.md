# asc::std::as_const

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

头文件路径为：`<asc/std/utility>`。

`asc::std::as_const`以常量左值引用观察已有对象而不复制它。

标准语义参考：[cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility)。

## 函数原型

```cpp
namespace asc::std {
template<typename T> [[nodiscard]] constexpr add_const_t<T>& as_const(T& value) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 被观察左值对象的类型，可以已带const限定。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 被以常量视角观察的对象；返回其const左值引用，对象本身不被修改也不被复制。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `add_const_t<T> &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |

## 约束说明

- 遵循标准约束。
- forward_like保留const/volatile限定和值类别。

## 调用示例

### SIMT · 读取布局字段的只读视图

局部布局字段初始化后，通过 const 引用读取行宽和行号。 一维网格每线程处理一条。输入 `[[2,8],[5,4]]` 得到 `[[16],[20]]`。

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

__global__ void tile_utility_as_const(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    auto layout = asc::std::make_pair(row[0], row[1]);
    const auto& view = asc::std::as_const(layout);
    output[i] = view.first * view.second;
}
```

## 关联API

- [本头文件的接口列表](asc_std_utility.md)
