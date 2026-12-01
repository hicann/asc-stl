# 临时区对齐（未发布）

- 排序和稳定分区按 GM 临时区的实际地址计算对齐填充，只有整段数组都放得下时才使用该缓冲。基数排序的元素区从直方图实际结束的位置开始划分。

## Changes (unreleased)

- Sort and stable partition align GM temporary storage using its actual address and use a buffer only when the entire array fits. Radix sort reserves its element buffer after the aligned histogram.
