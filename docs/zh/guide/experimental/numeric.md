# `<asc/numeric>` 实验接口

[逐项 API 参考](../../api/extension/bit_math_numeric_random/asc_numeric/api_reference.md)

使用本实验入口时，将仓库的 `experimental/include` 放在 `include` 之前。

## 提供什么能力

在昇腾 950（3510）的 SIMD 向量核中，对一整组寄存器元素做算术、比较、带进位运算或归约；对核内缓冲区（UB）中的连续数据做扫描、按轴归约和分桶统计。另有 Host 和设备都可用的整数溢出检查。

## 与标准侧有什么区别

标准侧的数值算法按值或迭代器组织计算。这里调用方可以直接传寄存器值、指定哪些位置参与，或传入 UB 上的输入和输出。安装入口和实验入口共用下面的整数检查接口。

### 整数检查

加、减、乘、除与收窄转换成功时，`asc::std::optional<T>` 含有计算结果。除零、溢出或无法表示目标值时返回空值；返回类型只表达有无结果。有输出参数的算术重载仍然在失败时写零，并返回 `true`。

```cpp
constexpr auto zero = asc::div_overflow(0, 2);
static_assert(zero.has_value() && *zero == 0);
static_assert(!asc::div_overflow(8, 0).has_value());
```

[add_overflow](../../api/extension/bit_math_numeric_random/asc_numeric/add_overflow.md) · [sub_overflow](../../api/extension/bit_math_numeric_random/asc_numeric/sub_overflow.md) · [mul_overflow](../../api/extension/bit_math_numeric_random/asc_numeric/mul_overflow.md) · [div_overflow](../../api/extension/bit_math_numeric_random/asc_numeric/div_overflow.md) · [overflow_cast](../../api/extension/bit_math_numeric_random/asc_numeric/overflow_cast.md)

以下实验原型位于 `asc` 命名空间，省略编译属性。

### 寄存器运算

每个 `vector_value<T>` 保存一组元素，位置从 0 开始编号。逐元素算术在屏蔽位置写零，比较在对应结果位写假。`multiply_add` 计算 `a*b+c`，`scaled_add` 计算 `dst+x*factor`。

**进位与借位。** 两个接口都接收 `uint32_t`。对每个有效位置，`add_carry` 计算 `a+b+input`，溢出 32 位时输出标志为 1。`sub_borrow` 计算 `a-b-(1-no_borrow_in)`。输入和输出都以 1 表示无借位、0 表示有借位。多字长减法的最低字传 1，高一字直接使用低一字的输出。例如 `0x00000001_00000000 - 1` 的低字得到 `0xffffffff`、标志 0，高字算 `1-0-1` 得到 0。

**寄存器归约。** `reduce_sum` 在位置 0 返回有效元素的和，其余位置为零，空掩码的和为零。`reduce_min/max` 在位置 0 返回极值，位置 1 保存首次取得该值的输入位置的原始位模式（浮点寄存器按同宽无符号整数读取该位置），其余位置为零。空掩码求最小值时位置 0 是整数上界或浮点正无穷，求最大值时是整数下界或浮点负无穷，此时没有有效索引。`reduce_mean` 要求至少一个有效位置，均值只读位置 0。即使输入位置 0 被屏蔽，也应从输出位置 0 取归约值。

**稀疏掩码。** 若只有位置 1 和 4 有效，`mask_offsets<uint32_t>(active)` 在这两处得到 0、1，分别表示前面有效元素的个数。它接受 `uint16_t` 和 `uint32_t`。`iota_values(10, 3, active)` 按原位置 `i` 计算 `10+3*i`，同样两处得到 13、22。

**`part` 的位置映射。** 下表中的 `i` 为输出或输入的元素下标，`p` 为合法的 `part`。转换掩码按输入元素位宽解释。

| 操作 | 合法选择与映射 |
|---|---|
| `multiply_wide`，32 位整数输入，64 位同符号性输出 | `p=0/1`，输出 `i` 是输入位置 `32*p+i` 两个元素的完整乘积。 |
| 寄存器 `vector_cast`，同宽 | 忽略 `part`，输入、输出位置相同。 |
| 寄存器 `vector_cast`，加宽 2 或 4 倍 | 设宽度比为 `k`，`0 <= p < k`，输出 `i` 取自输入 `k*i+p`。 |
| 寄存器 `vector_cast`，缩窄 2 或 4 倍（8/16/32 位元素） | 输入 `i` 写到输出 `k*i+p`。例如 32→16、`p=1` 写奇数位置。 |

宽乘或异宽转换的 `part` 越界时返回全零寄存器。宽乘保留输入的符号性，例如有符号的 −3 × 7 得到 64 位的 −21。两个 4 位数打包在一个字节时，转换分段按 4 位元素计算，打包位置以对应 CANN 接口为准。

上述寄存器运算仅支持 Ascend 950PR 和 950DT 的 AIV（`dav-3510`）。宽乘用 `asc_mull` 生成乘积的低、高字，再用 `asc_intlv` 组成 64 位结果。寄存器转换按输入、输出类型调用对应的小写接口，例如 `asc_int162int32` 和 `asc_float2int32_ru_sat`。可选类型、舍入、饱和模式取决于该转换；不支持的组合在编译时报错。使用指令选择的饱和模式时，调用方在 VF 外保存原策略，调用 `asc_set_saturation_strategy(asc_override_strategy::USE_API)`，VF 完成后恢复原策略。

```cpp
template <class T>
vector_value<T> add(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;

template <class T>
vector_value<T> add_carry(
    vector_value<T> a,
    vector_value<T> b,
    vector_mask input,
    vector_mask& output,
    vector_mask active) noexcept;

template <class T>
vector_value<T> divide(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;

template <class T>
vector_mask equal(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;

template <class T>
vector_mask greater(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;

template <class T>
vector_mask greater_equal(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;

template <class T>
vector_value<T> iota_values(T first, T step, vector_mask active) noexcept;

template <class T>
vector_mask less(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;

template <class T>
vector_mask less_equal(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;

template <class T>
vector_value<T> mask_offsets(vector_mask active) noexcept;

template <class T>
vector_value<T> multiply(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;

template <class T>
vector_value<T> multiply_add(
    vector_value<T> a,
    vector_value<T> b,
    vector_value<T> c,
    vector_mask active) noexcept;

template <class To, class T>
vector_value<To> multiply_wide(
    vector_value<T> x,
    vector_value<T> y,
    unsigned part,
    vector_mask active) noexcept;

template <class T>
vector_value<T> negate(vector_value<T> input, vector_mask active) noexcept;

template <class T>
vector_mask not_equal(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;

template <class T>
vector_value<T> reduce_max(vector_value<T> input, vector_mask active) noexcept;

template <class T>
vector_value<T> reduce_mean(vector_value<T> input, vector_mask active) noexcept;

template <class T>
vector_value<T> reduce_min(vector_value<T> input, vector_mask active) noexcept;

template <class T>
vector_value<T> reduce_sum(vector_value<T> input, vector_mask active) noexcept;

template <class T>
vector_value<T> scaled_add(vector_value<T> dst, vector_value<T> x, T factor, vector_mask active) noexcept;

template <class T>
vector_value<T> sub_borrow(
    vector_value<T> a,
    vector_value<T> b,
    vector_mask no_borrow_in,
    vector_mask& no_borrow_out,
    vector_mask active) noexcept;

template <class T>
vector_value<T> subtract(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;

template <class To, rounding_mode R = rounding_mode::nearest_even, saturation_mode S = saturation_mode::none, class From>
vector_value<To> vector_cast(vector_value<From> src, unsigned part, vector_mask active) noexcept;
```

寄存器加、减、乘、除分别调用 `asc_add`、`asc_sub`、`asc_mul`、`asc_div`。带进位加法和带借位减法分别调用 `asc_addc` 和 `asc_subc`。对有效位置求和、求最小值、求最大值分别调用 `asc_reduce_sum`、`asc_reduce_min`、`asc_reduce_max`。

### UB 逐元素运算

通过 `<asc/std/span>` 或 `<asc/numeric>` 可使用元素类型限定宏 `asc_stl_lib_simt_ubuf`。在 AIV/SIMD 下，它展开为 `__ubuf__`，因此 `asc::std::span<asc_stl_lib_simt_ubuf float>` 保留 UB 地址空间，编译器会拒绝用 GM 指针构造这个视图。以下四参数 `asc::add` 等 UB 运算仅在 AIV/SIMD 下提供。

在纯 SIMT 和普通 Host 编译中，该宏展开为空。在纯 SIMT 核中，仍用 `extern __ubuf__ float shared[]` 声明动态 UB，再用 `asc::std::span<asc_stl_lib_simt_ubuf float> view(shared, n)` 访问其中的 `n` 个元素。这样可以避免模板实参上的 `-Wignored-attributes` 告警。此时视图类型是 `asc::std::span<float>`，实际访问的地址由传入的指针决定。

`x`、`y` 或 `input` 提供输入，`dst` 接收等长的输出；比较和逻辑运算用一个字节写出每个位置的真假值。乘加重载读取 `dst` 的原值再累加。长度一致是调用的先决条件。定义 `asc_stl_lib_enable_device_assertions` 时，违反先决条件会终止执行。默认关闭检查。原型末尾未命名的字节区是工作区参数，当前实现未使用。

整数加、减、乘按元素宽度保留低位。`divide` 直接执行整数除法，调用方应保证除数非零且商可表示。需要检查数值结果时使用标量 `*_overflow`。`multiply_add` 计算 `dst[i] += a[i]*b[i]`，`scaled_add` 计算 `dst[i] += x[i]*factor`。两者均使用原有的 `dst[i]`，浮点接口不保证 FMA 的单次舍入。

```cpp
template <class T>
void add(
    asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void divide(
    asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void equal(
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void greater(
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void greater_equal(
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void less(
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void less_equal(
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void logical_and(
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void logical_not(
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> input,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void logical_or(
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void logical_xor(
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void multiply(
    asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void multiply_add(
    asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> a,
    asc::std::span<asc_stl_lib_simt_ubuf const T> b) noexcept;

template <class T>
void negate(
    asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void not_equal(
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
void scaled_add(
    asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    T factor) noexcept;

template <class T>
void subtract(
    asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

### 标量与 UB 类型转换

`rounded_cast<To>(value)` 默认舍入到最近偶数，例如 2.5 和 3.5 转为整数分别得到 2 和 4。`R` 仅在浮点转整数时选择舍入方式。定向舍入调用 CANN 的单精度 SIMT 数学函数，使用 `float` 输入以保留源精度。调用方须保证输入有限且舍入或截断后的值能由目标整数表示；NaN、无穷和越界输入没有饱和或错误返回。寄存器与 UB 的 `vector_cast` 均默认 `nearest_even`、`none`（不饱和）。

| UB 的源类型 → 目标类型 | 行为 |
|---|---|
| 有符号或无符号的标准整数（8/16/32/64 位，如 `int8_t`） → 同组整数 | 支持。`finite` 把越界值限制在目标范围，`none` 使用整数转换。 |
| `float` ↔ `float16`、`bfloat16`、`float8_e4m3fn`、`float8_e5m2` | 由 `numeric_convert` 支持的模式执行。 |
| `int32_t` → `int4`；`int4` → `int32_t` | 前者要求 `finite`，后者支持两种饱和模式。 |
| 其他组合，包括 `float` → `int32_t` | 返回 `unsupported`。 |

低精度格式组合受 `is_numeric_conversion_supported_v<To, From, R, S>` 的构建条件限制，例如 fast-math 下不可用。不支持的类型或转换模式组合返回 `unsupported`，不写入 `dst`。支持的转换要求两个视图等长。定义 `asc_stl_lib_enable_device_assertions` 后，长度不等会终止执行。默认关闭这项诊断，调用前仍须保证等长。

```cpp
template <class To, rounding_mode R = rounding_mode::nearest_even, class From>
To rounded_cast(From value) noexcept;

template <class To, rounding_mode R = rounding_mode::nearest_even, saturation_mode S = saturation_mode::none, class From>
execution_status vector_cast(
    asc::std::span<asc_stl_lib_simt_ubuf To> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const From> src) noexcept;
```

### 按轴归约与前缀和

以下 UB 接口返回 `execution_status`。调用后先检查 `success()`。

**归约。** 轴号越界、目标维数不为 1 或目标长度与归约后的长度不符时返回 `invalid_argument`。轴号和目标维数有效，但输入维数超过 2 时返回 `unsupported`。失败时不改写输出。对长度为 0 的归约轴，求和和 `reduce_any` 每项写 0，求积和 `reduce_all` 每项写 1。均值、极值及极值索引需要产生结果时返回 `invalid_argument`。

**扫描。** 输入输出维数不同，或在一维、二维视图上指定了无效的轴或不一致的形状，返回 `invalid_argument`。输入输出维数相同但超出一维、二维范围时返回 `unsupported`。失败时不改写输出。

归约的目标是一维视图，扫描的输出与输入同形。`argmin`、`argmax` 可以写出下标或包含值和下标的 `indexed_value<T>`，并列时取首次出现的位置。

当需要写出结果时，整型下标必须能表示归约轴上的所有位置。例如，`uint8_t` 可以表示长度为 256 的轴上从 0 到 255 的下标。轴长达到 257 时，函数返回 `invalid_argument`，保留原输出，即使极值在第一个位置也如此。

一维归约仅接受 `axis=0`，`dst` 必须是一维且长度为 1。对 `M×N` 输入，`axis=0` 固定列、遍历行，输出长度为 `N`；`axis=1` 固定行、遍历列，输出长度为 `M`。目标形状或轴不合法时返回 `invalid_argument`。`argmin/argmax` 的索引从每条线的 0 开始，例：按行对 `[[8,3],[2,9]]` 取最大值下标，得到 `[0,1]`。

显式模板参数 `T` 决定输入转换和累加类型。对 `[200,200]`，`reduce_mean<uint8_t>` 的和回绕为 144，均值为 72；`reduce_mean<uint32_t>` 得到 200。整数均值用实际轴长度作除数，负商向零截断。`inclusive_scan` 用 `dst` 的元素类型逐项累加并包含当前位置，例如 `[2,3,4]` 得到 `[2,5,9]`。

```cpp
template <class T>
struct indexed_value {
    T value;
    asc::std::size_t index;
};

template <class T, class Input, class Output>
execution_status argmax(
    Output dst,
    Input src,
    unsigned axis,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T, class Input, class Output>
execution_status argmin(
    Output dst,
    Input src,
    unsigned axis,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class Output, class Input>
execution_status inclusive_scan(
    Output dst,
    Input src,
    unsigned axis,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T, class Input, class Output>
execution_status reduce_all(
    Output dst,
    Input src,
    unsigned axis,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T, class Input, class Output>
execution_status reduce_any(
    Output dst,
    Input src,
    unsigned axis,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T, class Input, class Output>
execution_status reduce_max(
    Output dst,
    Input src,
    unsigned axis,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T, class Input, class Output>
execution_status reduce_mean(
    Output dst,
    Input src,
    unsigned axis,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T, class Input, class Output>
execution_status reduce_min(
    Output dst,
    Input src,
    unsigned axis,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T, class Input, class Output>
execution_status reduce_product(
    Output dst,
    Input src,
    unsigned axis,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T, class Input, class Output>
execution_status reduce_sum(
    Output dst,
    Input src,
    unsigned axis,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

### UB 分桶统计与异或求和

`histogram(counts, values, edges)` 给出每个桶各自的样本数。`cumulative_histogram(counts, values, edges)` 从同一批原始样本重新分桶，然后将第 0 桶至当前桶的计数之和写入当前位置。两个函数都覆盖输出，可以独立调用。

| 参数 | 方向 | 含义 |
|---|---|---|
| `values` | 输入 | UB 中的样本，顺序任意，允许为空。 |
| `edges` | 输入 | UB 中严格递增的边界，至少两个，与样本使用相同的类型 `T`。 |
| `counts` | 输出 | UB 中可写的整数计数，每个桶恰好一个元素。传入带类型的 span 时，从其元素类型推导 `Count`；省略且无法推导时默认 `asc::std::uint32_t`。 |

例如，`bins` 是可写的 UB `uint32_t` 指针，`values` 和 `edges` 是只读的 UB `int` 视图。调用 `asc::histogram<int>({bins, 2}, values, edges)` 会使用默认计数类型；累计版本的调用方式相同。

**边界与输出。** 第 `i` 桶是左闭右开区间 `[edges[i], edges[i+1])`。小于首边界、等于或大于末边界的样本均跳过；恰好等于内部边界的样本进入右侧桶。取 `edges=[0,10,20]`、`values=[-1,0,9,10,19,20,21]`，普通直方图写出 `[2,2]`，累计直方图写出 `[2,4]`。参数合法时先清零，空样本使所有桶为零。

**长度与错误。** 对 `E` 个边界，唯一合法的输出长度是 `E-1`。例如 3 个边界配 2 个计数合法，配 1 个、3 个或更多均返回 `invalid_argument`。边界不足两个、未严格递增或样本总数超过 `Count` 上限也返回同一错误。两种接口都在写入前完成这些检查，失败时原有桶值保留。容量按全部输入样本计算，即使 256 个样本全在区间外，用 `uint8_t` 计数仍会失败。

`reduce_xor_sum` 将两路输入归约为一个结果，沿用归约接口的状态返回。两路长度不同或 `dst.size() != 1` 时返回 `invalid_argument`，不写入目标。两路均为空且目标长度为 1 时写入零并返回 `success`。使用 `T` 累加 `Σ(x[i] ^ y[i])`，结果写入 `dst[0]`。

```cpp
template <class T, class Count = asc::std::uint32_t>
execution_status cumulative_histogram(
    asc::std::span<asc_stl_lib_simt_ubuf Count> counts,
    asc::std::span<asc_stl_lib_simt_ubuf const T> values,
    asc::std::span<asc_stl_lib_simt_ubuf const T> edges) noexcept;

template <class T, class Count = asc::std::uint32_t>
execution_status histogram(
    asc::std::span<asc_stl_lib_simt_ubuf Count> counts,
    asc::std::span<asc_stl_lib_simt_ubuf const T> values,
    asc::std::span<asc_stl_lib_simt_ubuf const T> edges) noexcept;

template <class T>
execution_status reduce_xor_sum(
    asc::std::span<asc_stl_lib_simt_ubuf T> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const T> x,
    asc::std::span<asc_stl_lib_simt_ubuf const T> y,
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## 调用示例

以下为分块加法算子的 VF。调用方将两个输入块搬入 32 字节对齐的 UB，在搬入流水与向量流水同步后调用 `asc_vf_call<add_tile>(out, a, b, length)`。以 67 个 `uint32_t` 元素为例，第一轮处理 64 个，第二轮只读写余下的 3 个。

```cpp
#include <asc/numeric>

using Word = asc::std::uint32_t;

__simd_vf__ inline void add_tile(__ubuf__ Word* out, __ubuf__ const Word* a,
                                 __ubuf__ const Word* b, unsigned length)
{
    asc::std::span<asc_stl_lib_simt_ubuf const Word> lhs(a, length), rhs(b, length);
    asc::std::span<asc_stl_lib_simt_ubuf Word> dst(out, length);
    unsigned remaining = length;
    while (remaining != 0) {
        const unsigned offset = length - remaining;
        const auto active = asc::next_mask<Word>(remaining);
        const auto x = asc::load_vector(lhs, offset, 1, active);
        const auto y = asc::load_vector(rhs, offset, 1, active);
        asc::store_vector(dst, offset, 1, asc::add(x, y, active), active);
    }
}
```

[寄存器加宽乘法](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_arith/asc_mull.html) · [asc_intlv](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_permute_sel/asc_intlv.html) · [asc_int162int32](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162int32.html) · [asc_float2int32](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_float2int32.html) · [asc_set_saturation_strategy](https://asc.gitcode.com/api/SIMD-API/c_api/spr/asc_set_saturation_strategy.html)

## 同一块残差加法的两种重载

上一例在 VF 中调用 add(x, y, active)，只处理寄存器掩码选中的位置。下面的 AIV 控制段直接接收两块等长的 UB 输入，用 add(dst, x, y, work) 写回整块。n 是有效元素数，scratch 可以为空，计算结束后可将结果搬出 UB。例如两块 [2,5,8] 和 [1,3,4] 得到 [3,8,12]。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline void add_residual(__ubuf__ float* output,
    __ubuf__ const float* activation, __ubuf__ const float* residual, unsigned n)
{
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte> scratch;
    asc::add(asc::std::span(output, n), asc::std::span(activation, n),
                    asc::std::span(residual, n), scratch);
}
#endif
```

## 用饱和转换输出字节图像

量化算子已把像素舍入为 int32_t。UB 重载按两个视图的长度处理整块，用 finite 将每个整数限制在 uint8_t 范围。对 [-4,0,127,300] 得到 [0,0,127,255]。寄存器重载额外接收 part 和 active，以便调用方安排窄化结果在寄存器中的位置。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status store_pixels(__ubuf__ unsigned char* pixels,
                                                     __ubuf__ const int* quantized, unsigned count)
{
    return asc::vector_cast<unsigned char, asc::rounding_mode::nearest_even, asc::saturation_mode::finite>(
        asc::std::span(pixels, count), asc::std::span(quantized, count));
}
#endif
```

## 在 VF 中把像素舍入为整数

一次处理 UB 中的 1 至 64 个 float。输入须为有限值且舍入结果在 int 范围内。输入和输出同为 32 位，part 取 0，active 只选中有效样本。默认的最近偶数舍入将 [1.5,2.5,3.5] 转为 [2,2,4]。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void round_pixels(__ubuf__ const float* src, __ubuf__ int* dst, unsigned n)
{
    auto active = asc::first_n_mask<float>(n);
    auto x = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(src, n), 0, 1, active);
    auto rounded = asc::vector_cast<int>(x, 0, active);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf int>(dst, n), 0, 1, rounded, active);
}
#endif
```

## 在 SIMT 线程中选择右侧采样点

对每个非负浮点坐标向上取整，得到线性插值时右侧样本的整数位置。输入坐标已限制在有效采样区间，取整结果能用 int 表示。例如 [0,1.25,2.75] 得到 [0,2,3]。

```cpp
#include <asc/numeric>

__global__ void right_sample(const float* position, int* index, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) index[i] = asc::rounded_cast<int, asc::rounding_mode::toward_positive>(position[i]);
}
```
