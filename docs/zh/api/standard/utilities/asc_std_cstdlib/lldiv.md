# asc::std::lldiv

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

头文件路径为：`<asc/std/cstdlib>`。

`asc::std::lldiv`同时计算整数商和余数并返回对应结果结构。

标准语义参考：[cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib)。

## 函数原型

```cpp
namespace asc::std {
constexpr lldiv_t lldiv(long long numerator, long long denominator) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `numerator` | 输入 | `long long` 类型的被除数。 |
| `denominator` | 输入 | `long long` 类型的除数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `lldiv_t` | `quot` 保存商，`rem` 保存余数，两者均为 `long long`。 |

## 约束说明

ASC-STL 将零除数替换为 1，结果为原被除数和余数 0。商必须能用对应的有符号整数类型表示；最小值除以 −1 的商超出该范围。

## 调用示例

`out` 指向全局内存，可写入 6 个 `int`。函数接收两个 long long，返回 lldiv_t 对象，成员 quot 与 rem 都是 long long。long long 的 −7 除以 3 得到商 −2、余数 −1。被除数为 0 时两项都为 0。最后两项检查零除数的 ASC-STL 行为，−9 除以替代值 1 得到 −9 和 0。预期写入 `[-2, -1, 0, 0, -9, 0]`。

```cpp
#include <asc/std/cstdlib>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdlib_lldiv(__gm__ int* out)
{
    const s::lldiv_t r0 = s::lldiv(-7LL, 3LL);
    const s::lldiv_t r1 = s::lldiv(0LL, 3LL);
    out[0] = static_cast<int>(r0.quot);
    out[1] = static_cast<int>(r0.rem);
    out[2] = static_cast<int>(r1.quot);
    out[3] = static_cast<int>(r1.rem);
    const auto zero = s::lldiv(-9LL, 0LL);
    out[4] = static_cast<int>(zero.quot);
    out[5] = static_cast<int>(zero.rem);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdlib.md)
