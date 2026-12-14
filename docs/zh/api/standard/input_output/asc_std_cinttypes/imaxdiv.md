# asc::std::imaxdiv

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

`asc::std::imaxdiv` 将两个 `intmax_t` 整数相除，在一次调用中返回商和余数。

## 函数原型

```cpp
namespace asc::std {
constexpr imaxdiv_t imaxdiv(intmax_t numerator, intmax_t denominator) noexcept;
}  // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `numerator` | 输入 | `intmax_t` 类型的被除数。 |
| `denominator` | 输入 | `intmax_t` 类型的除数。传入 0 时，本实现按 1 计算。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `imaxdiv_t` | `quot` 为向零截断的商。`rem` 为余数，当其非零时与被除数同号。 |

## 约束说明

必须排除最小 intmax_t 除以 −1，该商无法表示。对零除数，本实现使用 1 代替并返回 {numerator, 0}；按标准 C 语义编写的可移植代码应先排除零除数。

## 调用示例

### SIMT 编程：将像素编号转成行列坐标

在按行连续存储的图像中，用非负像素编号除以图像宽度，商是行号，余数是列号。每个线程从 `indices` 读一个有效编号，调用一次 `imaxdiv`，然后分别写入 `rows` 和 `columns`。三个缓冲区各容纳 `count` 个元素，一维网格覆盖全部编号。

宽度 `width` 为正数。输入编号 `[0, 4, 5, 13]`、宽度 5 时，输出行号 `[0, 0, 1, 2]`、列号 `[0, 4, 0, 3]`。若误传零宽度，线程直接返回，输出缓冲区保持原值。

```cpp
#include <asc/std/cinttypes>

__global__ void locate_pixels(const asc::std::intmax_t* indices, asc::std::intmax_t* rows,
                              asc::std::intmax_t* columns, unsigned count, unsigned width)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count || width == 0) {
        return;
    }
    const auto position = asc::std::imaxdiv(indices[i], width);
    rows[i] = position.quot;
    columns[i] = position.rem;
}
```

## 关联API

- [SIMD 控制段使用同一函数取得块坐标，再搬运整块数据。](imaxdiv_t.md)
- [本头文件的接口列表](asc_std_cinttypes.md)
