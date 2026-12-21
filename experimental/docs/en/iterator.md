# <asc/iterator>

## Preconditions and results

Bind iterators before dereference. Positions, strides and displacements must be representable. Components of a zip iterator must advance by equal distances. Comparisons and distance queries retain their value results.

Define `ASC_ENABLE_ASSERTIONS` before including headers to terminate on a precondition violation. Checks are off by default. The caller must always meet the preconditions.
