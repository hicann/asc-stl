# asc::std::to_chars_result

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

`asc::std::to_chars_result`保存字符写入停止位置和错误状态。

标准语义参考：[cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv)。

## 声明

```cpp
namespace asc::std {
struct to_chars_result;
} // namespace asc::std
```

## 约束说明

- 支持所有标准有符号/无符号整数类型以及2至36进制。
- AI Core SIMD编程 缓冲区必须是local或generic地址空间的普通char指针。

## 调用示例

### SIMT 编程：在数值键后追加分隔符

每线程从一个 0～999 的行号生成一个 4 字符键，前三个位置供十进制数字使用。`to_chars_result::ptr` 指向数字末尾，程序从该位置写冒号，剩余字节补空格。输入 `[7, 42, 123]` 得到 `["7:  ", "42: ", "123:"]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void make_record_keys(const unsigned* ids, char* keys, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char* first = keys + 4 * i;
    const asc::std::to_chars_result r = asc::std::to_chars(first, first + 3, ids[i]);
    if (r.ec == asc::std::errc{}) {
        *r.ptr = ':';
        for (char* p = r.ptr + 1; p != first + 4; ++p) {
            *p = ' ';
        }
    } else {
        for (unsigned col = 0; col < 4; ++col) {
            first[col] = '*';
        }
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_charconv.md)
