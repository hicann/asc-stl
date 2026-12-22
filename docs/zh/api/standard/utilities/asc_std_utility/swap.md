# asc::std::swap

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

头文件为 `<asc/std/utility>`。交换两个对象的值，或逐元素交换两个同长数组。以下原型以等价的公开类型条件表达约束，省略实现使用的内部返回别名。

## 函数原型

```cpp
template <class T>
constexpr void swap(T& left, asc::std::type_identity_t<T>& right)
    noexcept(asc::std::is_nothrow_move_constructible_v<T> && asc::std::is_nothrow_move_assignable_v<T>);
```

```cpp
template <class T, asc::std::size_t N>
constexpr void swap(T (&left)[N], T (&right)[N])
    noexcept(asc::std::is_nothrow_swappable_v<T>);
```

```cpp
template <class T1, class T2, enable_if_t<is_swappable_v<T1> && is_swappable_v<T2>, int> = 0>
constexpr void swap(pair<T1, T2>& left, pair<T1, T2>& right) noexcept(noexcept(left.swap(right)));
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `T` | 输入 | 两个对象或数组元素的类型。 |
| `N` | 输入 | 两个数组的相同长度。 |
| `T1`、`T2` | 输入 | 两个可交换的元素类型。 |
| `left` | 输入/输出 | 第一个有效对象或数组。 |
| `right` | 输入/输出 | 第二个有效对象或数组。 |

## 返回值说明

无返回值。

## 约束说明

`pair` 重载逐项交换，支持元素自定义的 `swap`。若成员为引用，交换所引用的值，保持原绑定。

普通对象重载要求类型可移动构造并可移动赋值；数组重载要求元素可交换，且不覆盖可适用的数组参数相关查找重载。Device 支持满足类型约束的原生 GM/UB 算术对象引用，以寄存器临时值完成交换；调用方须保证地址有效并提供必要的线程间同步。Host 保留按对象类型构造临时值的行为。

## 调用示例

### SIMT · 交换输入中的高低通道

先在局部暂存两个通道，再交换输出顺序。 一维网格每线程处理一条。输入 `[[3,7],[1,8]]` 得到 `[[7,3],[8,1]]`。

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

__global__ void tile_utility_swap(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    int low = row[0], high = row[1];
    asc::std::swap(low, high);
    output[2 * i] = low;
    output[2 * i + 1] = high;
}
```

## 关联API

- [<asc/std/utility>](asc_std_utility.md)
- [swap(unique_lock/shared_lock)](../../concurrency/asc_std_mutex/swap.md)
