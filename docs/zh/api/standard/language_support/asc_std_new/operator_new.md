# ::operator new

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

头文件路径为：`<asc/std/new>`。

全局placement `operator new`返回调用方提供的存储地址，供显式对象构造使用；接口不分配内存。

标准语义参考：[cppreference `new`](https://en.cppreference.com/w/cpp/header/new)。

## 函数原型

```cpp
void* operator new(__SIZE_TYPE__, void* ptr) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| 未命名的 `size_t` | 输入 | 请求构造的对象占用的字节数。函数直接返回第二个参数，无需按此大小申请空间。 |
| `ptr` | 输入 | 类型为 `void*`，指向调用方准备的存储。该区域须容纳整个对象，并满足对象类型的对齐要求。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `void*` | 返回调用方提供的定位存储地址。 |

## 约束说明

直接调用 ::operator new(size, ptr) 只返回 ptr。定位 new 表达式随后在原存储中构造对象。对于需要析构的对象，先显式析构，再复用或归还存储；局部字节缓冲区由作用域管理。

## 调用示例

`out` 指向可容纳 4 个 `int` 的全局内存。第一个参数是字节数，第二个是满足 record 对齐和容量要求的 void*。直接调用只返回地址。placement new 表达式在该处开始对象生命周期。结束第一个对象后可复用相同存储构造第二个对象，launder 后读到 −4。预期写入 `[1, 7, 1, -4]`。

```cpp
#include <asc/std/new>

namespace s = asc::std;

struct record { const int value; };

extern "C" __global__ __vector__ void example_new_operator_new(__gm__ int* out)
{
    alignas(record) unsigned char storage[sizeof(record)];
    void* address = static_cast<void*>(storage);
    void* returned = ::operator new(sizeof(record), address);
    out[0] = returned == address;
    auto* first = ::new (returned) record{7};
    out[1] = first->value;
    first->~record();
    auto* second = ::new (address) record{-4};
    out[2] = static_cast<void*>(second) == address;
    out[3] = s::launder(first)->value;
    second->~record();
}
```

## 关联API

- [本头文件的接口列表](asc_std_new.md)
