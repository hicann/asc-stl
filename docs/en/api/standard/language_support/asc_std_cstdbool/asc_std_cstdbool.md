# Header asc/std/cstdbool

`__bool_true_false_are_defined` is a C++17 compatibility macro. `bool` has two values, `true` and `false`. Converting them to `int` gives 1 and 0, respectively. These language features are available in both C++17 and C++20.

## Usage

```cpp
#include <asc/std/cstdbool>
```

In C++17 this header defines `__bool_true_false_are_defined` as 1 unless it already has a definition. In C++20 the header leaves it as it was. See [__bool_true_false_are_defined](bool_true_false_are_defined.md) for the kernel output in each mode.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [__bool_true_false_are_defined](bool_true_false_are_defined.md) | Macro | C++17 only | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
