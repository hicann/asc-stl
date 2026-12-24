# <asc/mdspan>

## Preconditions and results

Dimension indices must be smaller than the rank. Strides, offsets and reachable ranges must be representable. External DLPack descriptors are validated independently. Disabling library checks does not disable import or export exceptions.

Define `asc_stl_lib_enable_assertions` before including headers to terminate on a precondition violation. Checks are off by default. The caller must always meet the preconditions.
