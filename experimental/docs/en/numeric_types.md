# Low-precision scalars, SIMD conversions and packing

Place `experimental/include` before `include` to select the experimental header. Use only `include` for the installed version. Select one entry per translation unit. Both support C++17 and C++20.

[Twelve formats and API examples](../../../docs/en/api/extension/bit_math_numeric_random/asc_numeric_types/asc_numeric_types.md) · [Conversion matrix](../../../docs/en/api/extension/bit_math_numeric_random/asc_numeric_types/numeric_convert.md) · [Native mapping](../../../docs/en/api/extension/bit_math_numeric_random/asc_numeric_types/native_numeric_t.md)

## Choosing an operation

- Use `numeric_convert<To>(value, active, pos)` for floating-point vectors. Omit `pos` when converting between FP16 and BF16.
- For an existing file or GM code, read it with `from_bits<T>(bits)` and write it back with `to_bits(value)`. Both preserve NaN sign and payload.
- For a numerical input, check `is_numeric_conversion_supported_v<To, From, R, S>` before using `numeric_convert<To, R, S>(value)`. The function deduces `From` from the argument. These directions share one scalar template. Use `pack_int4` and `unpack_int4` for INT4 batches in SIMD registers.
- For a native `half`, use `from_native_numeric<float16>(value)`. Use `to_native_numeric(value)` to pass a wrapper to a native operation. Both require `numeric_format_traits<T>::has_native_type`.

The experimental header converts eight low-precision floating-point scalars to and from `float` on the host and in Ascend 950 SIMT and SIMD scalar code. Place `experimental/include` before `include`. Use C++17 or C++20 with strict floating point and target `dav-3510` for kernels.

| Target or direction | Rounding R / saturation S | Numerical behavior |
| --- | --- | --- |
| `float16`, `bfloat16` | All four modes / `none` | Pure SIMT uses SDK FP16 and BF16 conversions. Other paths use integer encoding. |
| `float8_e4m3fn`, `float8_e5m2` | `nearest_even` / `none` or `finite` | Finite maxima are 448 and 57344. Overflow with `none` yields NaN and signed infinity respectively. `finite` clamps overflow and maps NaN to zero. |
| `float8_e8m0` | `nearest_even`, `toward_zero`, `toward_positive` / `none` or `finite` | Unsigned powers of two. Zero maps to 2^-127. Negative values and NaNs map to code 255. Nearest uses numerical distance and even codes on ties. Exponent overflow produces code 255 with `none` and 254 with `finite`. |
| `hifloat8` | `nearest_even` / `none` or `finite` | Variable exponent and fraction widths, one zero, NaN code 0x80 and infinity codes 0x6f and 0xef. `finite` clamps overflow to ±32768. |
| `float4_e2m1`, `float4_e1m2` | `nearest_even` / `none` or `finite` | The low nibble of one byte holds the scalar. Both policies clamp to ±6 or ±1.75 respectively and map NaN to zero. |
| Floating wrapper → `float` | `nearest_even` / `none` | Recover the value. NaN payloads may change. |
| `asc::std::int32_t` → `int4` | `nearest_even` / `finite` | Clamp to [−8, 7] before encoding. |
| `int4` → `asc::std::int32_t` | `nearest_even` / `none` | Sign-extend the four-bit two’s complement. |

`numeric_convert<To, R, S>(value)` deduces the source type. The defaults are `nearest_even` and `none`. Direct floating-wrapper conversions widen finite inputs exactly to `float` before rounding for the destination. Same-type conversions preserve bits. Use `pack_elements` and `unpack_element` for the two codes in an `x2` format. Defining `__FAST_MATH__` disables all pairs.

Pure SIMT uses `__float2half_{rn,rz,ru,rd}`, `__float2bfloat16_{rn,rz,ru,rd}`, `__half2float` and `__bfloat162float`. The suffixes mean nearest even, toward zero, toward positive infinity and toward negative infinity. Scalar FP8, HiFloat8 and FP4 are emulated. Native mappings transfer the bit representation only.

## Sharing encodings between host and kernel

On the host, `auto code = asc::to_bits(asc::numeric_convert<asc::float8_e4m3fn>(1.5f));` produces `0x3c`. Copy the encoded array to GM. Each SIMT thread expands one weight.

```cpp
#include <asc/numeric_types>

__global__ void decode_weights(const unsigned char* src, float* dst, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < n) {
        auto w = asc::from_bits<asc::float8_e4m3fn>(src[i]);
        dst[i] = asc::numeric_convert<float>(w);
    }
}
```

## Packing three weights into two bytes

Allocate `count / 2 + count % 2` output bytes on the Host. Keep input and output separate. Skip the launch for zero elements. Otherwise size the one-dimensional grid by output bytes. Assigning a whole byte to each thread prevents two threads from updating different halves of the same byte.

```cpp
#include <asc/numeric_types>

__global__ void pack_weights(const asc::std::int32_t* src, asc::std::uint8_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count / 2 + count % 2) {
        return;
    }
    using r = asc::rounding_mode;
    using s = asc::saturation_mode;
    const auto j = 2 * i;
    const auto low = asc::numeric_convert<asc::int4, r::nearest_even, s::finite>(src[j]);
    const asc::std::int32_t next = j + 1 < count ? src[j + 1] : 0;
    const auto high = asc::numeric_convert<asc::int4, r::nearest_even, s::finite>(next);
    dst[i] = asc::to_bits(asc::pack_elements<asc::int4x2>(asc::to_bits(low), asc::to_bits(high)));
}
```

| Thread | Read | Clamp to [−8, 7] | Low and high nibbles | Write |
| --- | --- | --- | --- | --- |
| 0 | −9, 7 | −8, 7 | `0x8`, `0x7` | `0x78` |
| 1 | −1, missing | −1, zero padding | `0xf`, `0x0` | `0x0f` |

The [unpacking kernel](../../../docs/en/api/extension/bit_math_numeric_random/asc_numeric_types/unpack_element.md) uses the original count of 3. Thread `i` reads `src[i / 2]` and selects nibble `i % 2`. `unpack_element` returns an unsigned code. Apply `from_bits<int4>` and `numeric_convert<asc::std::int32_t>` to recover signed weights `[-8, 7, -1]`. The kernel chooses the padding. `pack_elements` requires both codes.

## Floating-point conversions in SIMD registers

Call `asc::numeric_convert<destination register type>` inside an Ascend 950 AIV vector function. Use C++17 or C++20, strict floating point and `--asc-aicore-lang --npu-arch=dav-3510`. Compile host scalar conversions separately in an ordinary C++ source file. `is_numeric_conversion_supported_v` covers scalar conversions only.

### Signatures and parameters

These signatures summarize the individual source overloads using `From` and omit template constraints. Specify `To` explicitly. The compiler deduces `From` from `value`. Each call returns a `To` register without accessing GM or UB.

```cpp
template<class To, class From>
__simd_callee__ To numeric_convert(From value, vector_bool active) noexcept;

template<class To, class From, class Position>
__simd_callee__ To numeric_convert(From value, vector_bool active, Position pos) noexcept;
```

- `active` selects source positions. Unused result positions are zero. Equal-width conversions between FP16 and BF16 take two arguments.
- For different widths, pass a compile-time tag `pos` selecting positions in the narrower register. Narrowing writes those positions and widening reads them.
- `ASC_POSITION_EVEN` and `ASC_POSITION_ODD` select indices `2*i` and `2*i+1`. The four tags `ASC_DISPERSE_FIRST_QUARTER`, `ASC_DISPERSE_SECOND_QUARTER`, `ASC_DISPERSE_THIRD_QUARTER` and `ASC_DISPERSE_FOURTH_QUARTER` select indices `4*i`, `4*i+1`, `4*i+2` and `4*i+3`, respectively.

### Supported directions and SDK calls

Each direction directly invokes one SDK function. Use B as the template argument for A → B and A for B → A. Only the listed overloads are available. E8M0 retains its scalar conversion.

| Input A | Input B | Position tag | A → B | B → A |
| --- | --- | --- | --- | --- |
| `vector_float` | `vector_half` | Even/odd | [`asc_float2half_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_float2half.html) | [`asc_half2float`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_half2float.html) |
| `vector_float` | `vector_bfloat16_t` | Even/odd | [`asc_float2bfloat16_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_float2bfloat16.html) | [`asc_bfloat162float`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_bfloat162float.html) |
| `vector_half` | `vector_bfloat16_t` | None | [`asc_half2bfloat16_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_half2bfloat16.html) | [`asc_bfloat162half_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_bfloat162half.html) |
| `vector_float` | `vector_fp8_e4m3fn_t` | Quarter | [`asc_float2e4m3_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_float2e4m3.html) | [`asc_e4m32float`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_e4m32float.html) |
| `vector_float` | `vector_fp8_e5m2_t` | Quarter | [`asc_float2e5m2_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_float2e5m2.html) | [`asc_e5m22float`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_e5m22float.html) |
| `vector_float` | `vector_hifloat8_t` | Quarter | [`asc_float2hif8_rna`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_float2hif8.html) | [`asc_hif82float`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_hif82float.html) |
| `vector_half` | `vector_hifloat8_t` | Even/odd | [`asc_half2hif8_rna`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_half2hif8.html) | [`asc_hif82half`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_hif82half.html) |
| `vector_bfloat16_t` | `vector_fp4x2_e2m1_t` | Quarter | [`asc_bfloat162e2m1x2_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_bfloat162e2m1x2.html) | [`asc_e2m1x22bfloat16`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_e2m1x22bfloat16.html) |
| `vector_bfloat16_t` | `vector_fp4x2_e1m2_t` | Quarter | [`asc_bfloat162e1m2x2_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_bfloat162e1m2x2.html) | [`asc_e1m2x22bfloat16`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_e1m2x22bfloat16.html) |

`_rn` rounds ties to even. Narrowing to HiFloat8 uses `_rna`, which rounds ties away from zero. For example, `1.0625f` converts back to `1.125f` on the vector path and to `1.0f` with scalar `nearest_even`. Vector overloads take no scalar rounding or saturation parameters and leave the [saturation settings](https://asc.gitcode.com/api/SIMD-API/c_api/spr/asc_set_saturation_flag.html) unchanged. The selected instruction and current settings determine overflow and special values.

### Masks and register layout

- Use B32, B16 and B8 prefix masks for FP32, 16-bit and 8-bit inputs respectively. To narrow the first `n` FP32 values to FP8, use `asc_update_mask_b32(n)`. To widen the same group, cover `4*n` source bytes with a B8 mask. Mask creation updates the count argument.
- BF16 and FP4 conversions operate on pairs. The first and second BF16 elements map to the low and high nibbles of a byte. For `m` pairs, cover `2*m` elements with B16 when narrowing and `4*m` bytes with B8 when widening. Pad an odd tail with zero and store only valid elements.
- Position tags leave gaps. `numeric_convert` preserves the hardware layout. Rearrange the output separately if contiguous FP8 or FP4 storage is needed.

### Kernel example

Each block quantizes 64 FP32 values to E4M3FN and converts them back to FP32 to measure quantization error. `count` specifies 0 to 64 valid elements per row. Allocate full input and output rows. The output tail is zero.

```cpp
#include <asc/numeric_types>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__simd_vf__ inline void quantize_row(__ubuf__ float* x, __ubuf__ float* y, unsigned count)
{
    unsigned bytes = 4 * count;
    const auto write_mask = asc_update_mask_b32(count);
    const auto read_mask = asc_update_mask_b8(bytes);
    auto codes = asc::numeric_convert<vector_fp8_e4m3fn_t>(
        asc_loadalign(x), write_mask, ASC_DISPERSE_SECOND_QUARTER);
    auto values = asc::numeric_convert<vector_float>(codes, read_mask, ASC_DISPERSE_SECOND_QUARTER);
    asc_storealign(y, values, asc_create_mask_b32(PAT_ALL));
}
#endif

__global__ __vector__ void quantize_rows(__gm__ float* input, __gm__ float* output, unsigned count)
{
#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
    asc_init();
    __ubuf__ float x[64], y[64];
    asc_copy_gm2ub(x, input + block_idx * 64, sizeof(x));
    asc_sync();
    quantize_row(x, y, count);
    asc_sync();
    asc_copy_ub2gm(output + block_idx * 64, y, sizeof(y));
    asc_sync();
#endif
}
```

With `count = 3`, the FP8 codes land at byte offsets 1, 5 and 9. The read mask covers 12 bytes and the tag selects those three offsets. The [device test](../../test/numeric_types/vector_float.asc) runs both directions independently. The [host reference](../../test/numeric_types/vector_float.cpp) checks individual bytes, positions and mask boundaries.

## INT4 conversion in SIMD registers

On the AIV of Ascend 950PR / 950DT, process 64 signed weights per call. Use the experimental header, `dav-3510`, strict floating-point mode and a CANN SDK with position tags and register permutations. Call these functions inside a `__simd_vf__` function. Host and pure SIMT code use the scalar interface. `is_numeric_conversion_supported_v` covers only scalar `numeric_convert` combinations.

```cpp
namespace asc {
__simd_callee__ inline vector_int4x2_t pack_int4(vector_int32_t values, vector_bool active) noexcept;
__simd_callee__ inline vector_int32_t unpack_int4(vector_int4x2_t packed, vector_bool active) noexcept;
}
```

| Function | Input and result |
| --- | --- |
| `pack_int4(values, active)` | `values` holds 64 INT32 elements. Clamp each selected value to [−8, 7] and encode it in four-bit two’s complement. Byte `j` holds element `2*j` in the low nibble and `2*j+1` in the high nibble. The first 32 bytes are contiguous. The remaining 224 bytes are zero. |
| `unpack_int4(packed, active)` | Read only the first 32 bytes of `packed`. Sign-extend the nibbles to 64 INT32 elements in their original order. Code `0xf` decodes to −1. |

Both functions take a B32 mask `active` with one selection per **INT32 element**. Inactive positions become zero and subsequent elements keep their positions. Selecting only index 1 with value 7 yields `0x70` in the first byte. Both functions return a register by value. They take no rounding or saturation arguments and perform no GM transfers.

### Ascend API calls

1. [`asc_int322int16_sat`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int322int16.html) narrows under `active` with saturation. [`asc_pack_to_low`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_permute_sel/asc_pack_to_low.html) collects the even positions. The preferred conversion is [`asc_int162int4x2_sat`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162int4x2.html). If the position-tagged overload is unavailable, use [`asc_int162half_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162half.html) followed by [`asc_half2int4x2_rn_sat`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_half2int4x2.html). All INT16 values fit in the finite range of `half`. Every integer in [−8, 7] is exact and rounding outside the interval preserves the saturated result.
2. `ASC_DISPERSE_FIRST_QUARTER` places bytes at positions 0, 4, 8 and so on. Two [`asc_pack_to_low`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_permute_sel/asc_pack_to_low.html) calls collect contiguous bytes. [`asc_select`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_permute_sel/asc_select.html) retains the first 32 bytes and clears the rest.
3. For unpacking, two [`asc_unpack_lower`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_permute_sel/asc_unpack.html) calls restore the spacing. [`asc_int4x22int16`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int4x22int16.html) sign-extends the nibbles. [`asc_intlv`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_permute_sel/asc_intlv.html) interleaves the values with zeros and [`asc_int162int32`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162int32.html) selects even positions under `active`.

### Kernel example

Each call processes `count` elements, from 0 to 64. Use separate UB buffers aligned to 32 bytes. `asc_loadalign` reads a full 256 bytes. Allocate and pad the input even for short tiles. The arithmetic mask does not shorten the load. The enclosing kernel handles GM transfers and synchronization.

```cpp
#include <asc/numeric_types>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__simd_vf__ inline void pack_tile(__ubuf__ int32_t* src, __ubuf__ int4b_t* dst, unsigned count)
{
    unsigned remaining = count;
    auto active = asc_update_mask_b32(remaining);
    auto packed = asc::pack_int4(asc_loadalign(src), active);
    unsigned bytes = (count + 1) / 2;
    asc_storealign(dst, packed, asc_update_mask_b8(bytes));
}

__simd_vf__ inline void unpack_tile(__ubuf__ int4b_t* src, __ubuf__ int32_t* dst, unsigned count)
{
    auto active = asc_update_mask_b32(count);
    auto values = asc::unpack_int4(asc_loadalign(src), active);
    asc_storealign(dst, values, active);
}
#endif
```

`asc_update_mask_b32` updates its argument, so packing uses a copy of `count`. A B8 store mask writes only `(count + 1) / 2` bytes. Packing `[-9, 7, -1]` with `count = 3` produces `0x78, 0x0f`. Pass 3 again to unpack and store `[-8, 7, -1]`. Inactive elements are zero in the register. Masked stores leave other memory locations unchanged.

The [device test](../../test/numeric_types/vector_int4.asc) shows transfers and synchronization. The [Host test](../../test/numeric_types/vector_int4.cpp) checks packing, unpacking and the round trip independently.

## Ascend interfaces and library operations

| Path | Implementation |
| --- | --- |
| Work distribution | The kernel uses [pure SIMT built-in variables](https://asc.gitcode.com/api/SIMT-API/SIMT_programming_intro/extended_syntax/builtin_variables.html) `blockIdx.x`, `blockDim.x` and `threadIdx.x`. Widen the multiplication to 64 bits before checking the tail. |
| Bit access and packing | The library reads and writes unsigned storage. Packing shifts the high code left four bits and ORs it with the low code. Extraction shifts right and masks with `0x0f`. |
| Scalar conversion | Pure SIMT uses SDK FP16 and BF16 operations. Other floating-point formats use software encoding. |
| Native interoperation | See [SIMT types](https://asc.gitcode.com/api/SIMT-API/SIMT_programming_intro/extended_syntax/builtin_data_types.html) and [SIMD types](https://asc.gitcode.com/api/SIMD-API/basic_api/data_structures/builtin_data_types.html). The eight floating-point and packed floating-point wrappers use bit copies. In SIMD, trivially copyable `int4x2_t` values use a bit copy. For older non-trivial wrappers, the public `val` member carries the byte. Both paths preserve the two nibbles. |

Single-element FP4 and `int4` codes passed to `from_bits` and both `pack_elements` arguments must be in [0, 15]. The index for `unpack_element` is 0 or 1. Invalid constant expressions fail to compile. Respect these preconditions at runtime. Define `asc_stl_lib_enable_assertions` for checked builds.

The design follows the separation of format, storage and conversion in CCCL. HiFloat8 and E1M2 use Ascend encodings. [CCCL cast.h](https://github.com/NVIDIA/cccl/blob/9bffa830fcdf1bec1c7b6fef1d013d6c0ee69f79/libcudacxx/include/cuda/std/__floating_point/cast.h) · [Ascend](https://asc.gitcode.com/guide/technical_appendix/floating_point_computation/ascendc_data_type_summary.html)
