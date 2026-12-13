# Header asc/warp

## Usage

```cpp
#include <asc/warp>
```

## Participation mask support

| Operation | Behavior on Ascend 950PR/950DT |
| --- | --- |
| Vote | `warp_ballot`, `warp_any` and `warp_all` vote over lanes active at the call. The underlying primitives take no participation mask. |
| Shuffle, match, partition | `selected` or `participants` filters eligible values or result bits among active lanes. It cannot bring an absent lane to the call. |
| Reduction | `warp_reduce_add/min/max` reduce current active lanes. Each receives the result. |
| Synchronization | `warp_sync(mask)` synchronizes only the selected subgroup of currently active lanes. |

Full CUDA/CCCL-style synchronization with explicitly named lanes remains unsupported pending hardware support.

## API List

- [Lane masks, active threads and voting](device/mask.md)
- [Shuffle values within a warp](device/shuffle.md)
- [Warp matching and reductions](device/match.md)
- [Partition and synchronize warp lanes](device/groups.md)
