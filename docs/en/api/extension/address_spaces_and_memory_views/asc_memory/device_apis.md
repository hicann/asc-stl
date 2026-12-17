# Extension device interfaces for asc/memory

A contiguous GM or UB Tensor API tensor can initialize a dynamic-extent standard span. Use `asc::as_tensor` to view a span as a one-dimensional tensor.

## Usage

```cpp
#include <asc/memory>
```

| Interface | Execution context |
| --- | --- |
| [Address spaces, alignment and temporary storage](device/address.md) | SIMT threads and scalar code |
| [Tensor conversion and indexed access](device/indexed.md) | AIV control code |
| [Register-indexed access](device/registers.md) | SIMD VF |
| [Pointer attributes](device/pointer.md) | Host |

## Preconditions and results

The checked UB `gather` and `scatter` overloads validate data-dependent indices, write conflicts and capacity. Inspect their results even with assertions off. Invalid indices yield `invalid_argument` and insufficient capacity yields `insufficient_storage`. Register overloads retain their value or store semantics.

For an `execution_status` result, inspect `success()` first. Only `execution_errc::backend_error` preserves a backend diagnostic in `native_code()`. Disabling assertions leaves these results intact.
