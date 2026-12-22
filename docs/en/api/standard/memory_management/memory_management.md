# Memory Management Library

Object lifetimes, allocators, and memory operations.

| Header | Function |
| --- | --- |
| [asc/std/memory](asc_std_memory/asc_std_memory.md) | Provides smart pointers, allocators, object construction and destruction, and uninitialized memory operations |
| [asc/std/scoped_allocator](asc_std_scoped_allocator/asc_std_scoped_allocator.md) | Stores an outer allocator and optional inner allocators. The outer allocator manages storage. Object construction forwards only the arguments supplied by the caller. |
