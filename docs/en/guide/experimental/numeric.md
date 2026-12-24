# `<asc/numeric>` experimental interface

[Per-API reference](../../api/extension/bit_math_numeric_random/asc_numeric/api_reference.md)

To select this experimental entry point, put the repository’s `experimental/include` before `include` on the include path.

## Capabilities

On an Ascend 950 (3510) SIMD vector core, operate on selected register lanes or on data in the unified buffer (UB). Checked integer arithmetic is also available on the host and device.

## Differences from the standard library

The standard numeric algorithms accept values or iterator ranges. These overloads take registers and masks, or write directly into UB views. The installed and experimental headers share the checked integer operations below.

### Checked integers

Checked arithmetic and narrowing return an `asc::std::optional<T>` holding the result on success. Division by zero, overflow or an unrepresentable conversion returns an empty optional. The return type conveys presence only. Arithmetic overloads taking an output reference still write zero and return `true` on failure.

```cpp
constexpr auto zero = asc::div_overflow(0, 2);
static_assert(zero.has_value() && *zero == 0);
static_assert(!asc::div_overflow(8, 0).has_value());
```

[add_overflow](../../api/extension/bit_math_numeric_random/asc_numeric/add_overflow.md) · [sub_overflow](../../api/extension/bit_math_numeric_random/asc_numeric/sub_overflow.md) · [mul_overflow](../../api/extension/bit_math_numeric_random/asc_numeric/mul_overflow.md) · [div_overflow](../../api/extension/bit_math_numeric_random/asc_numeric/div_overflow.md) · [overflow_cast](../../api/extension/bit_math_numeric_random/asc_numeric/overflow_cast.md)

The following experimental declarations are in namespace `asc`. Compiler attributes are omitted.

### Register operations

A `vector_value<T>` holds lanes numbered from zero. Element-wise arithmetic writes zero in masked lanes and comparisons clear the corresponding result bits. Register `multiply_add` computes `a*b+c`; `scaled_add` computes `dst+x*factor`.

**Carry and borrow.** Both operations take `uint32_t` elements. In each active lane, `add_carry` computes `a+b+input` and sets the output flag on unsigned overflow. `sub_borrow` computes `a-b-(1-no_borrow_in)`. For both its input and output, 1 means no borrow and 0 means borrow. Start the low word with 1 and pass its flag directly to the high word. For `0x00000001_00000000 - 1`, the low word is `0xffffffff` with flag 0. The high word computes `1-0-1` and yields 0.

**Register reductions.** Read the result from lane 0 even when input lane 0 was masked. `reduce_sum` clears the remaining lanes and yields zero for an empty mask. `reduce_min/max` put the extremum in lane 0 and the raw bits of its first input index in lane 1 (read floating-point lane 1 as an unsigned integer of the same width). Other lanes are zero. For an empty mask, the minimum is the integer upper bound or positive infinity, the maximum is the integer lower bound or negative infinity, and there is no valid index. `reduce_mean` requires at least one active lane. Read its mean from lane 0 only.

**Sparse masks.** With only lanes 1 and 4 active, `mask_offsets<uint32_t>(active)` gives 0 and 1 in those lanes, counting earlier active lanes. It accepts `uint16_t` and `uint32_t`. In the same lanes, `iota_values(10, 3, active)` yields 13 and 22 using the physical lane number in `10+3*i`.

**Lane selection.** In the table, `i` is a lane number and `p` is a valid `part`. Conversion interprets the mask at the input element width.

| Operation | Valid selection and mapping |
|---|---|
| `multiply_wide`, 32-bit integers to 64-bit integers of the same signedness | For `p=0/1`, output lane `i` holds the complete product of input lane `32*p+i`. |
| Register `vector_cast`, equal widths | Ignores `part` and preserves lane numbers. |
| Register `vector_cast`, widening by a factor of 2 or 4 | For width ratio `k` and `0 <= p < k`, output lane `i` uses input lane `k*i+p`. |
| Register `vector_cast`, narrowing by a factor of 2 or 4 (8/16/32-bit elements) | Input lane `i` goes to output lane `k*i+p`. For example, 32→16 with `p=1` writes odd lanes. |

An out-of-range `part` for a wide product or width-changing cast returns an all-zero register. Wide multiplication preserves signedness, so signed −3 × 7 yields the 64-bit value −21. For packed pairs of 4-bit elements, the ratio uses the logical 4-bit width. See the individual CANN conversion for its packed layout.

These register operations require an Ascend 950PR or 950DT AIV (`dav-3510`). Wide multiplication uses `asc_mull` for low and high words, then `asc_intlv` to assemble 64-bit products. Register casts use typed instructions such as `asc_int162int32` and `asc_float2int32_ru_sat`. Each conversion supports specific types, rounding modes and saturation modes. Unsupported combinations are diagnosed at compile time. To use instruction-local saturation, save the current strategy outside the VF, call `asc_set_saturation_strategy(asc_override_strategy::USE_API)`, and restore the saved strategy once the VF completes.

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

Register addition, subtraction, multiplication and division call `asc_add`, `asc_sub`, `asc_mul` and `asc_div`. Carry and borrow operations call `asc_addc` and `asc_subc`. Sum, minimum and maximum over active lanes use `asc_reduce_sum`, `asc_reduce_min` and `asc_reduce_max`.

### Element-wise UB operations

Include `<asc/std/span>` or `<asc/numeric>` to use the element type qualifier `asc_stl_lib_simt_ubuf`. In AIV/SIMD it expands to `__ubuf__`, so `asc::std::span<asc_stl_lib_simt_ubuf float>` retains the UB address space and rejects a GM pointer at construction. The UB operations below, including the four-argument `asc::add`, are available only in AIV/SIMD.

In pure SIMT and ordinary host compilation the macro expands to nothing. In a pure SIMT kernel, declare dynamic UB storage with `extern __ubuf__ float shared[]` and use `asc::std::span<asc_stl_lib_simt_ubuf float> view(shared, n)` to access its `n` elements. This avoids the `-Wignored-attributes` diagnostic on a template argument. The view has type `asc::std::span<float>` and accesses the storage addressed by the supplied pointer.

`x`, `y` or `input` supply input elements. `dst` receives the output of the same length. Comparisons and logical operations write one byte per result. Multiply-add overloads accumulate into the old contents of `dst`. Matching lengths are a precondition. Define `asc_stl_lib_enable_device_assertions` to terminate execution on a violated precondition. Checks are off by default. The trailing unnamed byte span is an unused workspace parameter.

Integer add, subtract and multiply retain the low bits of the element width. Integer divide requires a nonzero divisor and a representable quotient. Use the scalar `*_overflow` operations for checked integer results. UB `multiply_add` computes `dst[i] += a[i]*b[i]`, and `scaled_add` computes `dst[i] += x[i]*factor`. Both read the original destination and make no single-rounding FMA guarantee.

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

### Scalar and UB conversions

`rounded_cast<To>(value)` defaults to nearest-even, so 2.5 and 3.5 convert to integers 2 and 4. The rounding selection applies only to floating-to-integer conversions. Directed rounding and nearest-even use single-precision CANN SIMT math. Use a `float` input to retain source precision. Supply a finite input whose rounded or truncated value fits the destination integer. NaN, infinity and out-of-range values have no saturation or error result. Register and UB `vector_cast` default to `nearest_even` and saturation `none`.

| UB source → destination | Behavior |
|---|---|
| Signed or unsigned integer (8/16/32/64 bits, e.g. `int8_t`) → another such integer | Supported. `finite` clamps to the destination range. `none` uses integer conversion. |
| `float` ↔ `float16`, `bfloat16`, `float8_e4m3fn`, `float8_e5m2` | Uses modes supported by `numeric_convert`. |
| `int32_t` → `int4` and `int4` → `int32_t` | The first requires `finite`. The reverse supports either saturation mode. |
| Other pairs, including `float` → `int32_t` | Returns `unsupported`. |

Low-precision conversions depend on the build conditions in `is_numeric_conversion_supported_v<To, From, R, S>`. Fast-math disables them. An unsupported combination of types or conversion modes returns `unsupported` without writing `dst`. Supported conversions require equal view lengths. Defining `asc_stl_lib_enable_device_assertions` makes a length mismatch terminate execution. This diagnostic is off by default. The caller must always supply equal lengths.

```cpp
template <class To, rounding_mode R = rounding_mode::nearest_even, class From>
To rounded_cast(From value) noexcept;

template <class To, rounding_mode R = rounding_mode::nearest_even, saturation_mode S = saturation_mode::none, class From>
execution_status vector_cast(
    asc::std::span<asc_stl_lib_simt_ubuf To> dst,
    asc::std::span<asc_stl_lib_simt_ubuf const From> src) noexcept;
```

### Axis reductions and prefix sums

These UB interfaces return `execution_status`. Check `success()` before using the result.

**Reductions.** An out-of-range axis, a destination of rank other than one, or an incorrect output length returns `invalid_argument`. With a valid axis and destination rank, an input rank above two returns `unsupported`. Failure leaves the output unchanged. For an empty reduction axis, sum and `reduce_any` produce zero per output, while product and `reduce_all` produce one. Means, extrema and their indices return `invalid_argument` when an output is required.

**Scan.** Different input and output ranks return `invalid_argument`. For rank one or two, an invalid axis or mismatched shape also returns `invalid_argument`. Other matching ranks return `unsupported`. Failure leaves the output unchanged.

Reductions write to a rank-one view. A scan preserves the input shape. `argmin` and `argmax` write either an index or an `indexed_value<T>` pair, selecting the first occurrence on ties.

When a result is required, the integer index type must represent every position on the reduction axis. For example, `uint8_t` can represent indices 0 through 255 for an axis of length 256. At length 257, the function returns `invalid_argument` and leaves the output unchanged, even if the extremum occurs first.

For rank one, only `axis=0` is valid and the destination must be rank one with length 1. For an `M×N` matrix, axis 0 fixes a column and visits the rows, producing `N` outputs. Axis 1 fixes a row and visits the columns, producing `M` outputs. Invalid axes or destination shapes return `invalid_argument`. The index from `argmin/argmax` starts at zero within each line. For example, row-wise argmax on `[[8,3],[2,9]]` gives `[0,1]`.

Explicit `T` determines input conversion and accumulation. For `[200,200]`, `reduce_mean<uint8_t>` wraps the sum to 144 and returns 72. With `uint32_t` it returns 200. Integral means use the actual axis length as divisor and truncate negative quotients toward zero. `inclusive_scan` accumulates in the destination element type and includes the current element: `[2,3,4]` yields `[2,5,9]`.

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

### UB histograms and XOR sum

`histogram(counts, values, edges)` writes the number of samples in each bin. `cumulative_histogram(counts, values, edges)` bins the same raw samples and writes the sum from bin 0 through the current bin. Both overwrite their output and can be called independently.

| Parameter | Direction | Meaning |
|---|---|---|
| `values` | Input | UB samples in any order. An empty input is valid. |
| `edges` | Input | At least two strictly increasing UB boundaries, of the same type `T` as the samples. |
| `counts` | Output | Writable UB integer counts, exactly one per bin. A typed span deduces `Count` from its element type. If omitted and deduction is unavailable, it defaults to `asc::std::uint32_t`. |

For example, let `bins` be a writable UB `uint32_t` pointer and let `values` and `edges` be read-only UB spans of `int`. The call `asc::histogram<int>({bins, 2}, values, edges)` uses the default count type. The cumulative overload accepts the same arguments.

**Boundaries and output.** Bin `i` covers `[edges[i], edges[i+1])`. Skip samples below the first edge or at or above the last. A sample equal to an interior edge goes into the bin on its right. With `edges=[0,10,20]` and `values=[-1,0,9,10,19,20,21]`, the ordinary histogram writes `[2,2]` and the cumulative histogram writes `[2,4]`. Valid calls zero the bins first, so empty samples yield all zeros.

**Lengths and errors.** For `E` edges the only valid output length is `E-1`. For example, three edges require two counts. One, three or more counts return `invalid_argument`. Fewer than two edges, edges that are not strictly increasing, or a total sample count beyond the maximum of `Count` give the same error. Both functions check these conditions before writing and preserve the original counts on failure. Capacity counts every sample, so 256 samples with `uint8_t` counts fail even if all lie outside the bins.

`reduce_xor_sum` reduces two ranges to one result and follows the reduction status convention. Unequal input lengths or `dst.size() != 1` return `invalid_argument` without changing the destination. Two empty inputs and a one-element destination write zero and return `success`. The operation accumulates `Σ(x[i] ^ y[i])` in `T` and writes the result to `dst[0]`.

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

## Operator example

This vector function adds two tiles. After copying the inputs to 32-byte-aligned UB and synchronizing the copy and vector pipelines, call `asc_vf_call<add_tile>(out, a, b, length)`. For a tile of 67 unsigned 32-bit elements, the first iteration processes 64 elements. The second reads and writes the remaining three.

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

[Register widening multiply](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_arith/asc_mull.html) · [asc_intlv](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_permute_sel/asc_intlv.html) · [asc_int162int32](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162int32.html) · [asc_float2int32](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_float2int32.html) · [asc_set_saturation_strategy](https://asc.gitcode.com/api/SIMD-API/c_api/spr/asc_set_saturation_strategy.html)

## Add a residual tile using UB views

The preceding VF calls add(x, y, active) for the lanes enabled in a register. The AIV control overload below takes two equal-length UB views and writes the entire tile with add(dst, x, y, work). n is the valid element count. An empty scratch span is sufficient. Inputs [2,5,8] and [1,3,4] produce [3,8,12].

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

## Store quantized pixels with saturation

The quantizer has already rounded its pixels to int32_t. The UB overload processes a whole tile described by the two spans. finite clips each integer to the uint8_t range, yielding [0,0,127,255] for [-4,0,127,300]. The register overload additionally takes part and active to control placement of narrowed lanes.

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

## Round pixels to integers in a VF

Process 1 to 64 floats in UB. Inputs are finite and each rounded result fits in an int. Both element types are 32 bits, so pass part 0 and enable only valid lanes. The default round-to-nearest-even maps [1.5,2.5,3.5] to [2,2,4].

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

## Select the right interpolation sample in SIMT

Round each nonnegative coordinate upward to obtain the right sample index for interpolation. The caller has bounded the coordinates to the sampled interval and the rounded results fit in int. Coordinates [0,1.25,2.75] produce [0,2,3].

```cpp
#include <asc/numeric>

__global__ void right_sample(const float* position, int* index, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) index[i] = asc::rounded_cast<int, asc::rounding_mode::toward_positive>(position[i]);
}
```
