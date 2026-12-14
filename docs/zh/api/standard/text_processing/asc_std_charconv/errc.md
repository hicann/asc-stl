# asc::std::errc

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

头文件路径为：`<asc/std/charconv>`、`<asc/std/system_error>`。

`asc::std::errc`列出本期整数转换及轻量错误接口支持的错误值。

标准语义参考：[cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv)。

## 声明

```cpp
namespace asc::std {
enum class errc;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/charconv>`、`<asc/std/system_error>`。

## 约束说明

- 支持所有标准有符号/无符号整数类型以及2至36进制。
- AI Core SIMD编程 缓冲区必须是local或generic地址空间的普通char指针。
- 提供invalid_argument、result_out_of_range和value_too_large错误值、对应特征及枚举比较操作。

## 调用示例

### SIMT 编程：标注定宽强度字段的解析错误

像素强度以三个 ASCII 字符存储，每线程解析一个字段，目标为 `unsigned char`。输出 0 表示字段完整，1 表示没有数字，2 表示超出 8 位范围，3 表示数字后还有字符。输入 `["042", "x03", "999", "42x"]` 得到 `[0, 1, 2, 3]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void classify_byte_fields(const char* fields, unsigned char* status, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* first = fields + 3 * i;
    const char* last = first + 3;
    unsigned char intensity = 0;
    const auto result = asc::std::from_chars(first, last, intensity);
    if (result.ec == asc::std::errc::invalid_argument) {
        status[i] = 1;
    } else if (result.ec == asc::std::errc::result_out_of_range) {
        status[i] = 2;
    } else {
        status[i] = result.ptr == last ? 0 : 3;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_charconv.md)
