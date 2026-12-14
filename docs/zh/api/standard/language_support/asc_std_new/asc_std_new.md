# 头文件asc/std/new

在调用方准备的存储中构造单个对象或数组，并提供定位新对象和选择重载所需的类型。

## 使用方式

```cpp
#include <asc/std/new>
```

[placement new](operator_new.md) 和 [placement new[]](operator_new_array.md) 在调用方提供的局部存储中构造分块记录和元素。[launder](launder.md) 取回替换后记录的指针，[nothrow](nothrow.md) 用标签选择可失败的通道查找。

在 SIMD 示例中，每个矢量核一次将最多八对分块元数据搬入 UB，完成本页的对象或标签操作后，将有效结果批量写回。SIMT 示例中每个线程独立处理一个分块。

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
