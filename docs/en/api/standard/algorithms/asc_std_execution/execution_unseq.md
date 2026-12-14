# asc::std::execution::unseq

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

Header: `<asc/std/execution>`.

`unseq` has declared type `const unsequenced_policy`. Pass it by value to a function that accepts this policy type.

Standard semantics reference: [cppreference `execution`](https://en.cppreference.com/w/cpp/header/execution).

## Declaration

```cpp
namespace asc::std::execution {
inline constexpr unsequenced_policy unseq{};
}  // namespace asc::std::execution
```

## Constraints

Policy types and constants can be used inside a kernel. To call an algorithm, check that its policy overload supports the current device mode. The policy object itself does not launch threads or set their number.

## Example

### SIMD programming: Compute independent residual magnitudes

Launch two vector cores. For this policy the caller-defined process uses only core zero, with independent active columns in each row. The vector operation computes the magnitude of each residual. Scheduling is implemented by this kernel. The data path uses Ascend C vector instructions.

GM buffers start on at least 32-byte boundaries. Each has rows physical records of 64 floats (256 bytes) each. For columns from 1 to 64 the mask updates the leading columns and copies the rest from the first input. DMA transfers the full final physical row. Zero rows, zero columns or more than 64 columns cause no stores. MTE2 precedes vector processing, V precedes MTE3, and the next DMA load waits for the preceding writeback before reusing UB. With columns = 2, let the first input rows start with [2,−3] and [1,4]. The two output prefixes are [2,3], [1,4]. Scalar control only issues transfers and advances the loop. MTE and V exchange the UB data. The final asc_sync waits for outstanding work before returning.

```cpp
#include <asc/std/execution>
#include <asc/std/type_traits>
#include "c_api/asc_simd.h"

namespace execution_unseq_simd_detail {
__simd_vf__ inline void transform(__ubuf__ float* values, unsigned valid)
{
    vector_bool active = asc_update_mask_b32(valid);
    vector_float current, result;
    asc_loadalign(current, values);
    asc_abs(result, current, active);
    asc_storealign(values, result, active);
}

template<class Policy>
__aicore__ void process(Policy&&, __gm__ float* input,
    __gm__ float* output, unsigned rows, unsigned columns)
{
    using Tag = asc::std::remove_cv_t<asc::std::remove_reference_t<Policy>>;
    static_assert(asc::std::is_execution_policy_v<Tag>);
    constexpr bool split_rows = asc::std::is_same_v<Tag, asc::std::execution::parallel_policy> ||
        asc::std::is_same_v<Tag, asc::std::execution::parallel_unsequenced_policy>;
    if ((!split_rows && block_idx != 0) || columns == 0 || columns > 64) {
        return;
    }
    const unsigned first = split_rows ? static_cast<unsigned>(block_idx) : 0;
    const unsigned stride = split_rows ? static_cast<unsigned>(block_num) : 1;
    asc_init();
    __ubuf__ float values[64];
    for (unsigned long long row = first; row < rows; row += stride) {
        const auto offset = 64 * row;
        asc_copy_gm2ub(values, input + offset, sizeof(values));
        asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
        asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
        transform(values, columns);
        asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
        asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
        asc_copy_ub2gm(output + offset, values, sizeof(values));
        asc_sync_notify(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
        asc_sync_wait(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
    }
    asc_sync();
}
}

__global__ __vector__ void execution_unseq_tiles_simd(__gm__ float* input,
    __gm__ float* output, unsigned rows, unsigned columns)
{
    execution_unseq_simd_detail::process(asc::std::execution::unseq, input, output, rows, columns);
}
```

### SIMT programming: Extract magnitudes before quantization

Compute element magnitudes, visiting independent columns in reverse order. The inputs must have magnitudes representable as int. Input [-2,5,-4,3,-1,8] gives [2,5,4,3,1,8].

Launch one block of 32 threads. The kernel distributes rows by thread index and stride. The example supplies process as the policy-taking entry point. The kernel implements this work assignment explicitly.

```cpp
#include <asc/std/execution>
#include "simt_api/asc_simt.h"

namespace execution_unseq_rows_simt_detail {
CANN_ASC_STL_SIMT_API void process(asc::std::execution::unsequenced_policy, const int* row, int* dst)
{
    for (unsigned j = 3; j > 0; --j) {
        const int x = row[j - 1];
        dst[j - 1] = x < 0 ? -x : x;
    }
}
}

__global__ void execution_unseq_rows_simt(const int* input, int* output, unsigned rows)
{
    const unsigned first = blockIdx.x * blockDim.x + threadIdx.x;
    const unsigned stride = blockDim.x * gridDim.x;
    for (unsigned row = first; row < rows; row += stride) {
        execution_unseq_rows_simt_detail::process(asc::std::execution::unseq, input + 3 * row, output + 3 * row);
    }
}
```

## Related APIs

- [API list for this header](asc_std_execution.md)
