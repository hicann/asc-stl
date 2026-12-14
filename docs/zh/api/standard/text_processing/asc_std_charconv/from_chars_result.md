# asc::std::from_chars_result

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

头文件路径为：`<asc/std/charconv>`。

`asc::std::from_chars_result`保存字符解析停止位置和错误状态。

标准语义参考：[cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv)。

## 声明

```cpp
namespace asc::std {
struct from_chars_result;
} // namespace asc::std
```

## 约束说明

- 支持所有标准有符号/无符号整数类型以及2至36进制。
- AI Core SIMD编程 缓冲区必须是local或generic地址空间的普通char指针。

## 调用示例

### SIMT 编程：从停止位置继续解析坐标

一个线程读取一条 5 字符记录，格式为十进制行号、冒号、十进制列号。第一次转换的 `ptr` 定位分隔符，第二次从下一个字符继续。行列均有效时写出一对坐标，否则一对均写 −1。记录 `"12:34"`、`"7:005"`、`"1x:34"` 分别得到 `[12, 34]`、`[7, 5]`、`[-1, -1]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void parse_tensor_coordinates(const char* records, int* coords, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* first = records + 5 * i;
    const char* last = first + 5;
    unsigned row = 0, col = 0;
    const asc::std::from_chars_result r = asc::std::from_chars(first, last, row);
    bool valid = r && r.ptr < last && *r.ptr == ':';
    if (valid) {
        const auto c = asc::std::from_chars(r.ptr + 1, last, col);
        valid = c && c.ptr == last;
    }
    coords[2 * i] = valid ? static_cast<int>(row) : -1;
    coords[2 * i + 1] = valid ? static_cast<int>(col) : -1;
}
```

## 关联API

- [本头文件的接口列表](asc_std_charconv.md)
