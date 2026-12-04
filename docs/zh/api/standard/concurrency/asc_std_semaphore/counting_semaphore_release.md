# asc::std::counting_semaphore::release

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

头文件为 `<asc/std/semaphore>`。

`asc::std::counting_semaphore::release`增加指定数量的信号量许可，并使可推进的等待者继续执行。

标准语义参考：[cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore)。

## 函数原型

所属类型：[`asc::std::counting_semaphore`](counting_semaphore.md)。

```cpp
void release(long long update = 1) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `update` | 输入 | long long 类型的非负许可数量。零表示不增加许可；增加后的计数不能超过 max()。 |

## 返回值说明

无返回值。

## 约束说明

在 950PR 上，一个线程先在对齐的全局内存中构造对象，其他 SIMT 线程才能使用它。待所有线程使用完毕，再析构对象。Host 可使用普通内存，AI Core SIMD 无法构造此对象。

## 调用示例

以一个 SIMT 线程执行。out 指向可写 5 个 int 的全局内存；另为 storage 提供至少 sizeof(Counter) 字节、满足 alignof(Counter) 的全局内存。初始计数为零，release(0) 后仍取不到许可。省略参数与显式传入 2 分别增加一个、两个许可。三次成功获取后计数清零，下一次返回 false。预期写入 `[0, 1, 1, 1, 0]`。

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>

namespace s = asc::std;

extern "C" __global__ void example_semaphore_counting_semaphore_release(int* out, void* storage)
{
    using Counter = s::counting_semaphore<3>;
    auto* gate = ::new (storage) Counter(0);
    gate->release(0);
    out[0] = gate->try_acquire();
    gate->release();
    gate->release(2);
    out[1] = gate->try_acquire();
    out[2] = gate->try_acquire();
    out[3] = gate->try_acquire();
    out[4] = gate->try_acquire();
    gate->~Counter();
}
```

## 关联API

- [`asc::std::counting_semaphore`](counting_semaphore.md)
- [本头文件的接口列表](asc_std_semaphore.md)
