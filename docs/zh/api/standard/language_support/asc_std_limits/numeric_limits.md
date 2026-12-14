# asc::std::numeric_limits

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

头文件路径为：`<asc/std/limits>`。

`asc::std::numeric_limits`提供类型可表示范围、精度和数值特征。

标准语义参考：[cppreference `limits`](https://en.cppreference.com/w/cpp/header/limits)。

## 声明

```cpp
namespace asc::std {
template<class T> class numeric_limits;
template<class T> class numeric_limits<const T>;
template<class T> class numeric_limits<volatile T>;
template<class T> class numeric_limits<const volatile T>;
} // namespace asc::std
```

查询类型由模板参数 `T` 决定。下面是九个静态成员函数的声明，`type` 是去掉顶层 `const` 和 `volatile` 后的 `T`。例如，`numeric_limits<const int>::max()` 返回 `int`。

```cpp
static constexpr type min() noexcept;
static constexpr type max() noexcept;
static constexpr type lowest() noexcept;
static constexpr type epsilon() noexcept;
static constexpr type round_error() noexcept;
static constexpr type infinity() noexcept;
static constexpr type quiet_NaN() noexcept;
static constexpr type signaling_NaN() noexcept;
static constexpr type denorm_min() noexcept;
```

### 可查询的成员

`numeric_limits<T>` 的静态成员不需要构造对象或传入函数参数。代码中的 `type` 是本实现公开的底层类型别名。

| 成员 | 含义 |
| --- | --- |
| `is_specialized`, `is_signed`, `is_integer`, `is_exact`, `is_bounded`, `is_modulo` | 分别说明是否提供特化、能否表示负数、是否为整数、数值表示是否精确、范围是否有界、整数运算是否按模回绕。 |
| `min()`, `lowest()`, `max()` | 对整数，min 与 lowest 相同。对浮点数，min 是最小正的正规数，lowest 是最小的有限值，max 是最大的有限值。 |
| `radix`, `digits`, `digits10`, `max_digits10` | 表示基数、有效基数位数、能原样转入的十进制有效位数，以及把浮点值转为十进制后再读回所需的有效位数。 |
| `min_exponent`, `max_exponent`, `min_exponent10`, `max_exponent10` | 正规浮点数的指数边界。以基数表示时，最小正规值等于 radix 的 min_exponent−1 次方；最大有限值小于 radix 的 max_exponent 次方。 |
| `epsilon()`, `round_error()`, `round_style` | 1 到下一可表示值的间隔、以最低有效位为单位的舍入误差界和舍入方式。 |
| `has_infinity`, `has_quiet_NaN`, `has_signaling_NaN`, `infinity()`, `quiet_NaN()`, `signaling_NaN()` | 先查标志，再取对应的无穷或 NaN 值。 |
| `has_denorm`, `denorm_min()`, `has_denorm_loss`, `tinyness_before` | 次正规数支持状态、最小正次正规表示（浮点格式不支持时返回该格式的最小正值，整数返回 0）、是否报告精度损失，以及是否在舍入前检测下溢。 |
| `is_iec559`, `traps` | 是否遵从 IEC 60559 浮点表示，以及该类型是否报告可能触发陷阱的算术操作。 |

精度与指数常量的类型是 int，`has_denorm` 和 `round_style` 分别使用本头的两种枚举，其余属性标志均为 bool。

C++17 和 C++20 下，标准整数、bool、float、double、long double 及其 const/volatile 形式均可查询；未特化的用户类型返回默认属性。half、bfloat16_t、三种 FP8 格式（E4M3、E5M2、E8M0）仅在相应类型由编译配置启用时提供特化。__float128 的特化还要求受支持的 Host 工具链；950 设备编译不提供该类型。E4M3 没有无穷，E5M2 有无穷，E8M0 没有符号位。对 double 和 long double，可以在编译期取得元数据；在 950 AI Core 上展示范围函数时应在编译期完成计算。

## 约束说明

- 支持全部标准算术类型及其cv限定形式。

## 调用示例

### SIMD 编程 · 初始化分块最大值

最大池化处理有限 `float` 时，可以用 `lowest()` 初始化每个通道的最大值，负数输入也能正确更新。每个向量核负责 8 个通道，输出按 32 字节对齐，为每个核分配 8 个 `float`。

```cpp
#include <asc/std/limits>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_max_seed(__ubuf__ float* tile)
{
    unsigned lanes = 8;
    vector_bool active = asc_update_mask_b32(lanes);
    vector_float seed;
    asc_duplicate_scalar(seed, asc::std::numeric_limits<float>::lowest(), active);
    asc_storealign(tile, seed, active);
}

__global__ __vector__ void init_channel_max(__gm__ float* output)
{
    asc_init();
    __ubuf__ float tile[8];
    fill_max_seed(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + block_idx * 8, tile, sizeof(tile));
    asc_sync();
}
```

启动 2 个核时，16 个输出位置都写入最小有限 `float`。`min()` 对浮点类型给出最小正规正数，用作初值会使全负输入的最大值出错。

### SIMT 编程 · 将整型像素饱和到字节

每个线程处理一个 `int` 像素。目标类型的 `min()` 和 `max()` 给出可以直接转换的闭区间。输入和输出分别容纳 `count` 个元素，一维网格覆盖所有像素。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>
#include <asc/std/limits>

__global__ void saturate_pixels(const int* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr int lo = asc::std::numeric_limits<unsigned char>::min();
    constexpr int hi = asc::std::numeric_limits<unsigned char>::max();
    output[i] = static_cast<unsigned char>(asc::std::clamp(input[i], lo, hi));
}
```

输入 `[-3, 0, 128, 255, 300]` 得到 `[0, 0, 128, 255, 255]`。

## 关联API

- [本头文件的接口列表](asc_std_limits.md)
