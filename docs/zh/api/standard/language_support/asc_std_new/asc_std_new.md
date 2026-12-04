# 头文件asc/std/new

在调用方准备的存储中构造单个对象或数组，并提供定位新对象和选择重载所需的类型。

## 使用方式

```cpp
#include <asc/std/new>
```

Kernel 调用与输出见 [operator_new](operator_new.md)。第一个参数是字节数，第二个是满足 record 对齐和容量要求的 void*。直接调用只返回地址。placement new 表达式在该处开始对象生命周期。结束第一个对象后可复用相同存储构造第二个对象，launder 后读到 −4。

两个定位分配函数位于全局命名空间。Host 采用系统 <new>。SIMD 提供相应的设备实现，SIMT 使用运行时的定位分配支持。align_val_t、两个标签类型、标签常量和 launder 位于 asc::std。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::launder](launder.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [::operator new](operator_new.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [::operator new\[\]](operator_new_array.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::align_val_t](align_val_t.md) | 枚举 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::destroying_delete_t](destroying_delete_t.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::destroying_delete](destroying_delete.md) | 变量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::nothrow](nothrow.md) | 变量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::nothrow_t](nothrow_t.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
