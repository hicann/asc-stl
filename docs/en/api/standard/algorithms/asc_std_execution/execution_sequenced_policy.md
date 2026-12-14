# asc::std::execution::sequenced_policy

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

`sequenced_policy` is the type of the predefined policy constant `seq`. Functions can use this type to distinguish overloads that take different policies.

Standard semantics reference: [cppreference `execution`](https://en.cppreference.com/w/cpp/header/execution).

## Declaration

```cpp
namespace asc::std::execution {
class sequenced_policy;
}  // namespace asc::std::execution
```

## Constraints

Policy types and constants can be used inside a kernel. To call an algorithm, check that its policy overload supports the current device mode. The policy object itself does not launch threads or set their number.

## Example

### SIMD programming: Track a running peak in sample order

Launch two vector cores. The sequenced entry activates core zero only and carries the previous time step across rows. Columns are independent. The vector operation computes a running maximum down each feature column. Scheduling is implemented by this kernel. The data path uses Ascend C vector instructions.

GM buffers start on at least 32-byte boundaries. Each has rows physical records of 64 floats (256 bytes) each. For columns from 1 to 64 the mask updates the leading columns and copies the rest from the first input. DMA transfers the full final physical row. Zero rows, zero columns or more than 64 columns cause no stores. MTE2 precedes vector processing, V precedes MTE3, and the next DMA load waits for the preceding writeback before reusing UB. With columns = 2, let the first input rows start with [2,−3] and [1,4]. The two output prefixes are [2,−3], [2,4]. Scalar control only issues transfers and advances the loop. MTE and V exchange the UB data. The final asc_sync waits for outstanding work before returning.

```cpp
#include <asc/std/execution>
#include "c_api/asc_simd.h"

namespace execution_sequenced_policy_simd_detail {
__simd_vf__ inline void transform(__ubuf__ float* values, __ubuf__ float* state, bool first, unsigned valid)
{
    vector_bool active = asc_update_mask_b32(valid);
    vector_float current, result;
    asc_loadalign(current, values);
    if (first) {
        asc_storealign(state, current, active);
        return;
    }
    vector_float previous;
    asc_loadalign(previous, state);
    asc_max(result, previous, current, active);
    asc_storealign(state, result, active);
    asc_storealign(values, result, active);
}

__aicore__ void process(asc::std::execution::sequenced_policy, __gm__ float* input,
    __gm__ float* output, unsigned rows, unsigned columns)
{
    if (block_idx != 0 || columns == 0 || columns > 64) {
        return;
    }
    const unsigned first = 0;
    const unsigned stride = 1;
    asc_init();
    __ubuf__ float values[64];
    __ubuf__ float state[64];
    for (unsigned long long row = first; row < rows; row += stride) {
        const auto offset = 64 * row;
        asc_copy_gm2ub(values, input + offset, sizeof(values));
        asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
        asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
        transform(values, state, row == 0, columns);
        asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
        asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
        asc_copy_ub2gm(output + offset, values, sizeof(values));
        asc_sync_notify(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
        asc_sync_wait(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
    }
    asc_sync();
}
}

__global__ __vector__ void execution_sequenced_policy_tiles_simd(__gm__ float* input,
    __gm__ float* output, unsigned rows, unsigned columns)
{
    execution_sequenced_policy_simd_detail::process(asc::std::execution::sequenced_policy{}, input, output, rows, columns);
}
```

### SIMT programming: Apply an ordered row filter

Starting from zero, update the row state as 2 * state + x. Input [2,5,4,3,1,8] gives [2,9,22,3,7,22].

Launch one block of 32 threads. The kernel distributes rows by thread index and stride. The example supplies process as the policy-taking entry point. The kernel implements this work assignment explicitly.

```cpp
#include <asc/std/execution>
#include "simt_api/asc_simt.h"

namespace execution_sequenced_policy_rows_simt_detail {
CANN_ASC_STL_SIMT_API void process(asc::std::execution::sequenced_policy, const int* row, int* dst)
{
    int state = 0;
    for (unsigned j = 0; j < 3; ++j) {
        state = 2 * state + row[j];
        dst[j] = state;
    }
}
}

__global__ void execution_sequenced_policy_rows_simt(const int* input, int* output, unsigned rows)
{
    const unsigned first = blockIdx.x * blockDim.x + threadIdx.x;
    const unsigned stride = blockDim.x * gridDim.x;
    for (unsigned row = first; row < rows; row += stride) {
        execution_sequenced_policy_rows_simt_detail::process(asc::std::execution::sequenced_policy{}, input + 3 * row, output + 3 * row);
    }
}
```

## Related APIs

- [API list for this header](asc_std_execution.md)
