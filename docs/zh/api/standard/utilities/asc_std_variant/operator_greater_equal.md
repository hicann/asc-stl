# `asc::std::operator>=`（variant）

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

头文件路径为：`<asc/std/variant>`。

右侧无值时返回 `true`，包括两侧都无值的情况。仅左侧无值时返回 `false`。两者都含值时，先比较活动索引，索引相同时比较所含值。

## 函数原型

以下为`asc::std`命名空间中的函数模板声明；执行空间宏已省略。

```cpp
template<class... Types>
constexpr bool operator>=(const variant<Types...>& left, const variant<Types...>& right);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 比较的左操作数，比较不修改它。 |
| `right` | 输入 | 比较的右操作数，比较不修改它。 |

`Types...`是双方相同的备选项类型列表。

## 返回值说明

返回`bool`，比较关系成立时为`true`，否则为`false`。

## 约束说明

- 每个备选项须支持对应的比较表达式，结果可转换为`bool`。
- 比较不会切换活跃备选项，也不分配内存。

## 调用示例

### SIMT · 比较两种编码的参数键

每个键由分支号和值组成。分支不同按声明次序比较，同分支按载荷比较。 一维网格每线程处理一条。输入 `[[0,9,1,0],[0,2,0,2],[1,5,1,1]]` 得到 `[[0],[1],[1]]`。

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_operator_greater_equal(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    using Key = asc::std::variant<int, unsigned>;
    const Key left = row[0] == 0 ? Key(row[1]) : Key(static_cast<unsigned>(row[1]));
    const Key right = row[2] == 0 ? Key(row[3]) : Key(static_cast<unsigned>(row[3]));
    output[i] = left >= right;
}
```

## 关联API

- [本头文件的接口列表](asc_std_variant.md)
