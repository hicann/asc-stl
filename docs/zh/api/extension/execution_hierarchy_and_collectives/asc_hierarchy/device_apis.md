# 头文件 asc/hierarchy

标准侧的数组和多维视图描述数据形状。拓展侧还能读取当前线程、线程块、Warp 和混合核子块的运行位置。

本页对应[拓展侧头文件](../../../../../../experimental/include/asc/hierarchy)。

## 使用方式

```cpp
#include <asc/hierarchy>
```

## API列表

| 接口 | 可用位置 |
| --- | --- |
| [三维尺寸与坐标](device/dimensions.md) | 标量代码 |
| [SIMT 线程、块、Warp 和子组编号](device/threads.md) | SIMT 线程 |
| [混合核的逻辑核与 AIV 子块](device/cores.md) | 混合核控制段 |

## 调用条件与返回值

产品代码应检查 `extent3d::try_count(out)` 的布尔结果。任一维为零时得到 0 并返回 `true`，乘积不可表示时返回 `false` 并保持 `out` 不变。两种结果在关闭断言时仍然有效。
