# asc::std::rotl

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

头文件路径为：`<asc/std/bit>`。

`asc::std::rotl` 按 int 参数 count 指定的位数循环向左移动无符号值。负数改为向相反方向旋转。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 函数原型

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr T rotl(const T value, const int count) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 无符号整数类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待循环左移的无符号整数值；移出的高位回填到低位。 |
| `count` | 输入 | 循环左移的位数；按T的位宽取模后生效，可为不小于位宽的值。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `T` | 旋转后的无符号值。实际旋转量按 T 的位宽取余，移出的一端回到另一端。 |

## 约束说明

可传入 `unsigned char`、`unsigned short`、`unsigned int`、`unsigned long` 或 `unsigned long long`。编译目标启用 128 位整数扩展时也接受 `__uint128_t`。

## 调用示例

### SIMT 编程：循环平移周期边界上的像素掩码

每个字节表示一行 8 个周期排列的像素，位 k 对应列 k。一个线程将一行掩码的列号循环加上 `shift`。输入 `0x81`、平移 +1 时，列 7 绕回列 0，得到 `0x03`；传 −1 得到 `0xc0`，传 8 恢复原掩码。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void shift_periodic_rows(const unsigned char* input, unsigned char* output, unsigned count, int shift)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = asc::std::rotl(input[i], shift);
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)
