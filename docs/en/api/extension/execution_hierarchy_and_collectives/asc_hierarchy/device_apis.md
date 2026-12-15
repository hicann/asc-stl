# Extension device queries for asc/hierarchy

Place the extension include directory before the public include directory to use the interfaces below on Ascend 950PR and 950DT.

## Usage

```cpp
#include <asc/hierarchy>
```

| Interface | Execution context |
| --- | --- |
| [Dimensions and coordinates](device/dimensions.md) | Scalar code |
| [SIMT threads, blocks, warps and subgroups](device/threads.md) | SIMT threads |
| [Logical cores and AIV sub-blocks](device/cores.md) | Mixed-kernel control code |

## Preconditions and results

Check the Boolean result of `extent3d::try_count(out)`. Any zero dimension produces zero and returns `true`. An unrepresentable product returns `false` and leaves `out` unchanged, even with assertions disabled.
