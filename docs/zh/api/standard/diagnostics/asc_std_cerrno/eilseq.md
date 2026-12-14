# EILSEQ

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

包含 `<asc/std/cerrno>` 后，Kernel 可以用错误码 `EILSEQ` 报告以下情况：字符转换遇到无效的字节序列。

## 声明

设备编译时，头文件提供如下固定值。Host 从平台 C 库取得同名宏。

```cpp
#define EILSEQ 84
```

## 约束说明

设备将 `EILSEQ` 定义为正的 int 常量 84。如果编译前已将该宏定义为其他值，此头会报编译错误。Kernel 可把该常量写入调用方的状态槽；读取宏本身不会产生错误或改变状态。Host 上按平台的 `<cerrno>` 解释错误码。

## 调用示例

### SIMT 编程 · 解码定长双字节 UTF-8 字段

输入是 `count` 个已经分好边界的双字节字段，占 `2 × count` 字节。每个字段应编码一个 U+0080 至 U+07FF 的字符。每个线程检查一个字段的首字节与续字节；非法字段写入替代字符 U+FFFD 和 `EILSEQ`。输出缓冲区各有 `count` 个元素，使用至少 `count` 个一维线程。

```cpp
#include <asc/std/cerrno>
#include <asc/std/cstddef>

__global__ void decode_utf8_pairs(const unsigned char* bytes, unsigned* codepoints,
                                  int* status, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned lead = bytes[2 * i];
    const unsigned tail = bytes[2 * i + 1];
    const bool valid = lead >= 0xc2 && lead <= 0xdf && (tail & 0xc0) == 0x80;
    codepoints[i] = valid ? ((lead & 0x1f) << 6) | (tail & 0x3f) : 0xfffd;
    status[i] = valid ? 0 : EILSEQ;
}
```

输入字段 `[C2 A2]`、`[C0 AF]`、`[DF 7F]`（十六进制）得到码点 `[U+00A2, U+FFFD, U+FFFD]` 和状态 `[0, 84, 84]`。后两项分别是过长编码和无效续字节。

## 关联API

- [本头文件的接口列表](asc_std_cerrno.md)
