# asc::lane_mask::operator^=

## 产品支持情况

<!-- npu="950" id1 -->
- Ascend 950PR&950DT系列产品：支持
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3系列产品：不支持
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2系列产品：不支持
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2推理产品：不支持
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas推理系列产品AI Core：不支持
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas推理系列产品Vector Core：不支持
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas训练系列产品：不支持
<!-- end id7 -->

## 功能说明

头文件为 `<asc/warp>`。

`asc::lane_mask::operator^=`把当前线程掩码更新为与另一掩码按位异或的结果。

## 函数原型

所属类型：[`asc::lane_mask`](lane_mask.md)。

```cpp
constexpr asc::lane_mask& operator^=(asc::lane_mask other) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入 | 另一个掩码。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `asc::lane_mask&` | 返回更新后的当前对象引用，可继续进行赋值或复合操作。 |

## 约束说明

运算直接修改左操作数，返回该掩码的引用。

## 调用示例

对输入的每组 32 个标记翻转选中标记，每个线程处理一个位图字。

```cpp
#include <asc/warp>

__global__ void ToggleFlags(const unsigned* flags, const unsigned* other, unsigned* result, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    asc::lane_mask bits{flags[i]};
    const asc::lane_mask selected{other[i]};
    bits ^= selected;
    result[i] = bits.value();
}
```

**预期结果**　flags[i] = 3、other[i] = 5 时，result[i] 为 6。

## 关联API

- [`asc::lane_mask`](lane_mask.md)：Warp内线程的位集合；第i位对应编号为i的线程。
