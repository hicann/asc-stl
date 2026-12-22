# asc::std::forward_like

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

`asc::std::forward_like`按示范类型复制const/volatile限定和值类别。

标准语义参考：[cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility)。

## 函数原型

以下是调用形态摘要；返回引用的cv限定和值类别以T&&为模型应用到U，实际类型通过实现中的类型计算取得。

```cpp
namespace asc::std {
template<class T, class U>
[[nodiscard]] constexpr decltype(auto) forward_like(U&& value) noexcept;
}
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 提供目标const/volatile限定和左／右值引用类别的参考类型。 |
| `U` | 实参的推导类型。返回表达式保留实参的 const/volatile 限定，叠加 `T` 的限定。引用类别由 `T&&` 折叠后的类型决定。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 提供“按示范类型复制const/volatile限定和值类别”使用的对象引用；被引用对象须在调用期间有效。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `decltype(auto)` | 返回按示范类型保留限定和值类别的引用，不构造新对象。 |

## 约束说明

- 遵循标准约束。
- forward_like保留const/volatile限定和值类别。

## 调用示例

### SIMT · 按描述符的限定符访问载荷

把拥有者的引用限定传播给成员，更新可写的暂存字段。 一维网格每线程处理一条。输入 `[[0],[5]]` 得到 `[[2],[7]]`。

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

struct PendingTile { int width; };

template<class Owner>
CANN_ASC_STL_API decltype(auto) tile_width(Owner&& owner)
{
    return asc::std::forward_like<Owner>(owner.width);
}

__global__ void tile_utility_forward_like(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    PendingTile tile{raw};
    tile_width(tile) += 2;
    output[i] = tile.width;
}
```

## 关联API

- [本头文件的接口列表](asc_std_utility.md)
