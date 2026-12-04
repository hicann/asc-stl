# Header asc/bit

The standard header `<asc/std/bit>` provides population counts and rotations. The experimental header also reverses bits, extracts or inserts bit fields, selects bytes, and applies masked operations to vectors.

See the [experimental header](../../../../../../experimental/include/asc/bit).

## Usage

```cpp
#include <asc/bit>
```

## API List

| Interface | Execution context |
| --- | --- |
| [Bit reversal, fields and set-bit lookup](device/scalar.md) | Scalar code |
| [Byte permutation and funnel shifts](device/words.md) | SIMT threads |
| [Register and UB bit operations](device/vectors.md) | AIV control code and SIMD vector functions |
