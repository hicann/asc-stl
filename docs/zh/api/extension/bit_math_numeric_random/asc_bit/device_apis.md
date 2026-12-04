# 头文件 asc/bit

标准侧 `<asc/std/bit>` 提供置位计数和循环移位。拓展侧还可反转全部位、提取或写入位域、重排字节，并在设备上按掩码处理多个元素。

本页对应[拓展侧头文件](../../../../../../experimental/include/asc/bit)。

## 使用方式

```cpp
#include <asc/bit>
```

## API列表

| 接口 | 可用位置 |
| --- | --- |
| [位反转、位域和置位查询](device/scalar.md) | 标量代码 |
| [字节重排与双字移位](device/words.md) | SIMT 线程 |
| [寄存器与 UB 的位运算](device/vectors.md) | AIV 控制段、SIMD VF |
