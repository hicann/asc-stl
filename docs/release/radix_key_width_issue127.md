# 排序键与空区间（未发布）

- 插入排序辅助函数直接处理空区间。基数排序辅助函数在浮点数及窄有符号整数的实际位宽内生成键，再扩展到 64 位。

## Changes (unreleased)

- The insertion-sort helper accepts empty ranges. Radix keys for floating-point values and narrow signed integers use the width of the input type before zero extension to 64 bits.
