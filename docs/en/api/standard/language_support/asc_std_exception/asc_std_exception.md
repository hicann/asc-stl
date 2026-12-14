# Header asc/std/exception

This header exposes the parameterless function `asc::std::terminate()`. It never returns. Call it when an error prevents execution from continuing.

## Usage

```cpp
#include <asc/std/exception>
```

The [terminate kernel example](terminate.md) describes what happens for both zero and nonzero readiness flags.

Validate tile descriptors before reading the payload. A valid empty tile produces zero. An out-of-range descriptor enters the termination path for the current execution location.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::terminate](terminate.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
