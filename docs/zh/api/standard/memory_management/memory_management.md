# 内存管理库

对象生命周期、分配器与内存操作。

| 头文件 | 功能 |
| --- | --- |
| [asc/std/memory](asc_std_memory/asc_std_memory.md) | 提供智能指针、分配器（allocator）、对象构造与销毁以及未初始化内存操作 |
| [asc/std/scoped_allocator](asc_std_scoped_allocator/asc_std_scoped_allocator.md) | 保存外层及可选的内层分配器。存储由外层分配器管理，构造对象时只转发调用方提供的实参。 |
