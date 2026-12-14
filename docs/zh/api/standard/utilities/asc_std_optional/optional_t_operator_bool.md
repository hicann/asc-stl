# asc::std::optional<T&>::operator bool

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

头文件路径为：`<asc/std/optional>`。

`asc::std::optional<T&>::operator bool`按`optional<T&>`的可用运算符规则处理当前对象及操作数。

标准语义参考：[cppreference `optional`](https://en.cppreference.com/w/cpp/header/optional)。

## 函数原型

以下位于对应expected或optional类内。

```cpp
constexpr explicit operator bool() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 当前对象处于有效或有值状态时返回`true`，否则返回`false`。 |

## 约束说明

- 引用特化仅允许安全的同类型左值绑定。
- 采用借用指针语义，不提供容易产生悬空引用的转换。

## 调用示例

### SIMT · 只在绑定工作槽时更新

输入 1 表示将引用绑定到局部工作槽，0 表示未绑定。被引用的对象在使用期间保持存活。 一维网格每线程处理一条。输入 `[[1],[0]]` 得到 `[[9],[4]]`。

```cpp
#include <asc/std/optional>
#include <asc/std/cstddef>

__global__ void tile_optional_t_operator_bool(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    int scratch = 4;
    asc::std::optional<int&> slot = raw ? asc::std::optional<int&>(scratch) : asc::std::optional<int&>{};
    if (slot) {
        *slot = 9;
    }
    output[i] = scratch;
}
```

## 关联API

- [本头文件的接口列表](asc_std_optional.md)
