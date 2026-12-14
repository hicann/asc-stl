# asc::std::cmp_greater_equal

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

`asc::std::cmp_greater_equal`在不同符号性的整数之间按名称指定关系安全比较。

标准语义参考：[cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility)。

## 函数原型

```cpp
namespace asc::std {
template<class T, class U> constexpr bool cmp_greater_equal(T left, U right) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 左侧操作数的整数类型；须为标准有符号或无符号整数类型（不含bool、char及其他字符编码类型）。 |
| `U` | 右侧操作数的整数类型；须为标准有符号或无符号整数类型（不含bool、char及其他字符编码类型）。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 参与比较的左侧整数值；与右操作数按数学值比较，不受两者符号性差异影响。 |
| `right` | 输入 | 参与比较的右侧整数值；与左操作数按数学值比较，不受两者符号性差异影响。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 条件成立时返回`true`，否则返回`false`。 |

## 约束说明

- 类型域包括signed char、unsigned char及标准有符号/无符号整数类型；排除bool、char、wchar_t、char8_t、char16_t和char32_t。

- 遵循标准整数约束。

## 调用示例

### SIMT · 比较带符号的坐标与无符号边界

按数学关系 `>=` 比较。负坐标不会因转换为无符号数而改变次序，边界字段须为非负数。 一维网格每线程处理一条。输入 `[[-1,2],[2,2],[4,2]]` 得到 `[[0],[1],[1]]`。

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

__global__ void tile_utility_cmp_greater_equal(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    const int coordinate = row[0];
    const auto boundary = static_cast<unsigned>(row[1]);
    output[i] = asc::std::cmp_greater_equal(coordinate, boundary);
}
```

## 关联API

- [本头文件的接口列表](asc_std_utility.md)
