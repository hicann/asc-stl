# asc::std::imaxabs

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

头文件为 `<asc/std/cinttypes>`。

`asc::std::imaxabs` 接收一个 `intmax_t` 整数，返回同一类型的绝对值。

## 函数原型

```cpp
namespace asc::std {
constexpr intmax_t imaxabs(intmax_t value) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | `intmax_t` 类型的有符号整数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `intmax_t` | 返回对应宽度有符号整数的绝对值。 |

## 约束说明

输入的数学绝对值必须能用 intmax_t 表示。对 950PR 上的最小负数，调用前需排除或单独处理。函数没有溢出状态返回值。

## 调用示例

### SIMT 编程：判断采样位置是否匹配

对齐两列采样记录时，每个线程比较一对 32 位有符号横坐标。先将坐标扩展成 `asc::std::intmax_t` 再相减，差值的绝对值最大为 4294967295，在 950PR 上可表示。偏差不超过 `radius` 时写 1，否则写 0。

`actual`、`expected` 和 `match` 均有 `count` 个元素。使用一维网格覆盖全部记录，额外的线程直接返回。例如 `actual = [-3, 12, 5]`、`expected = [0, 10, 5]`、`radius = 2` 时，绝对偏差为 `[3, 2, 0]`，`match` 得到 `[0, 1, 1]`。

```cpp
#include <asc/std/cinttypes>

__global__ void match_sample_positions(const int* actual, const int* expected, unsigned* match,
                                       unsigned count, unsigned radius)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::intmax_t delta = static_cast<asc::std::intmax_t>(actual[i]) - expected[i];
    match[i] = asc::std::imaxabs(delta) <= radius;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cinttypes.md)
