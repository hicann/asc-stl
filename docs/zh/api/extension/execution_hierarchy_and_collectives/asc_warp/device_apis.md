# 头文件 asc/warp

标准侧 `<asc/std/bit>` 和 `<asc/std/bitset>` 处理单个值的位。拓展侧提供 Warp 内线程之间的表决、换位、匹配、归约与分组。

本页对应[拓展侧头文件](../../../../../../experimental/include/asc/warp)。

## 使用方式

```cpp
#include <asc/warp>
```

## 参与掩码的支持范围

| 操作 | Ascend 950PR/950DT 的行为 |
| --- | --- |
| 表决 | `warp_ballot`、`warp_any`、`warp_all` 只统计到达调用点的活动线程，底层没有参与掩码参数。 |
| 换位、匹配、分组 | `selected`、`participants` 在活动线程中筛选可读取的值或结果位。掩码无法使未到场线程参与。 |
| 归约 | `warp_reduce_add/min/max` 汇总当前活动线程，各活动线程均取得结果。 |
| 同步 | `warp_sync(mask)` 只同步当前活动线程中选中的子组。 |

与 CUDA/CCCL 显式指定参与线程的同步操作相比，950 的功能尚不完整，需等待后续硬件支持。

## API列表

| 接口 | 可用位置 |
| --- | --- |
| [掩码、活动线程与表决](device/mask.md) | SIMT 线程 |
| [四种 Warp 换位](device/shuffle.md) | SIMT 线程 |
| [Warp 匹配和归约](device/match.md) | SIMT 线程 |
| [按条件划分子组与同步](device/groups.md) | SIMT 线程 |
