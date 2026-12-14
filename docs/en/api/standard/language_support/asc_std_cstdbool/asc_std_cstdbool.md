# Header asc/std/cstdbool

`__bool_true_false_are_defined` is a C++17 compatibility macro. `bool` has two values, `true` and `false`. Converting them to `int` gives 1 and 0, respectively. These language features are available in both C++17 and C++20.

## Usage

```cpp
#include <asc/std/cstdbool>
```

The [task enable example](bool_true_false_are_defined.md) converts C configuration fields to per-task masks and accounts for the visibility of the compatibility macro.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [__bool_true_false_are_defined](bool_true_false_are_defined.md) | Macro | C++17 only | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
