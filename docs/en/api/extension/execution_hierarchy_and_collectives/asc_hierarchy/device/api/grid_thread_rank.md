# `asc::grid_thread_rank`

## Product support

Ascend 950PR / 950DT, SIMT device code.

## Description

Return the linear grid-wide thread rank, block_index() × thread_count() + thread_index().

Header `<asc/hierarchy>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
asc::std::uint64_t grid_thread_rank() noexcept;
```

## Parameters

None.

## Return value

Return the linear grid-wide thread rank, block_index() × thread_count() + thread_index().

## Constraints

Query inside the current SIMT launch. The x coordinate varies fastest in linear ranks. The query performs no synchronization.

## Example

### Example use

Apply a bias to a flat array with the given three-dimensional shape. Each thread handles a grid-stride slice.

```cpp
#include <asc/hierarchy>

__global__ void add_bias(const float* input, float* output, asc::extent3d shape, float bias)
{
    unsigned long long count;
    if (!shape.try_count(count)) {
        return;
    }
    for (auto i = asc::grid_thread_rank(); i < count; i += asc::grid_thread_count()) {
        output[i] = input[i] + bias;
    }
}
```

[Full operator context](../dimensions.md)

### Example use

Launch two blocks of 8 × 4 threads. Each thread advances by the total number of threads until it reaches the end of the input.

```cpp
#include <asc/hierarchy>

__global__ void scale(const float* input, float* output, unsigned count, float factor)
{
    const auto stride = asc::grid_thread_count();
    for (auto i = asc::grid_thread_rank(); i < count; i += stride) {
        output[i] = input[i] * factor;
    }
}
```

[Full operator context](../threads.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__hierarchy/queries.h)
- [SIMT threads, blocks, warps and subgroups](../threads.md)
