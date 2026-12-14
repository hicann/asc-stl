# asc::std::make_tuple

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

头文件路径为：`<asc/std/tuple>`。

`asc::std::make_tuple`按类型退化规则从实参构造tuple。

标准语义参考：[cppreference `tuple`](https://en.cppreference.com/w/cpp/header/tuple)。

## 函数原型

```cpp
namespace asc::std {
template<class ...T> [[nodiscard]] constexpr tuple<unwrap_ref_decay_t<T>...> make_tuple(T&&... values) noexcept(is_nothrow_constructible_v<tuple<unwrap_ref_decay_t<T>...>, T...>);
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 各实参的类型；经decay及引用解包后决定结果tuple的对应元素类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `values` | 输入/输出 | 构造结果tuple的各实参；按值语义复制或移入结果，被移动的实参移动后处于有效但未指定状态。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `tuple<unwrap_ref_decay_t<T>...>` | 返回按给定元素或tuple组合得到的新tuple。 |

## 约束说明

- 工具本身不额外分配容器存储；元素构造、赋值、交换或传入可调用体仍可按其自身语义分配或抛出，不能据此保证整个调用不分配。

## 调用示例

### SIMT · 保存分块起点与宽度的值副本

从输入值构造描述符，用两个字段计算结束位置。 一维网格每线程处理一条。输入 `[[2,8],[5,0]]` 得到 `[[10],[5]]`。

```cpp
#include <asc/std/tuple>
#include <asc/std/cstddef>

__global__ void tile_tuple_make_tuple(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    const auto tile = asc::std::make_tuple(row[0], row[1]);
    output[i] = asc::std::get<0>(tile) + asc::std::get<1>(tile);
}
```

## 关联API

- [本头文件的接口列表](asc_std_tuple.md)
