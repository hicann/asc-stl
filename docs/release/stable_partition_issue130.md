# 稳定分区（未发布）

- 稳定分区在移动元素前只判断一次谓词，并保持两组内部的顺序。Device 接口要求输入区间连续且支持随机访问。

## Changes (unreleased)

- Stable partition evaluates its predicate once per element before moving the element and preserves order within each group. The device interface requires a contiguous random-access range.
