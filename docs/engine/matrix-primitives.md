# The matrix class

`igMatrix44f` ([header](../../include/dw4/maths/igMatrix44f.h), [source](../../src/engine/maths/igMatrix44f.inc)) is
Alchemy's 4x4 float matrix: sixteen floats, 64 bytes, by rows. Points are row vectors, multiplied from the left, so the
rows are the images of the axes and the last row is the translation (elements 12 to 14). Element 15 is the w a
point starts with; elements 3, 7 and 11 take part in the products and are zero in an affine matrix.

The class stands outside `Gap`, like the vectors, and its members have the kit's names and parameters
(`igMath/igMatrix44f.h`). The header also declares some of them as C functions over `float *`, by the names in
`symbols.txt`: these are the same functions, for the game's files whose matrices are still float arrays.

## Construction

| Form | Contents |
| --- | --- |
| `igMatrix44f()` | the identity |
| `igMatrix44f(int unused)` | what the memory holds; the parameter only selects it |
| four `igVec4f` | the rows |
| another matrix, `operator=` | a copy |

A local that another function fills is declared `igMatrix44f matrix(0);`, as the default constructor would write the
identity first.

## Which side an operation is on

- `make...` replaces the whole matrix. `set...` replaces only its own elements: the rotation leaves the fourth row and
  column, the translation leaves element 15.
- `pre...` applies before the matrix, in the space it maps from; `post...` after it, in the space it maps into.
- `multiply(a, b)` is `a * b`: `a` applies first. `multiply(a)` is `a * this`, so it puts `a` before the matrix.
- `preTranslation` adds the vector, taken along the matrix's own rows, to all four elements of the last row.
  `postTranslation` adds it to every row, scaled by the row's fourth element. Both hold for matrices that are not
  affine.

## Copying

`operator=` and the copy constructor go through `copyMatrix`, which tests `(destination | source) & 15`:

- Both 16-byte aligned: four quadword loads, then four quadword stores. The source is read whole before anything is
  written, so overlapping matrices copy correctly.
- Otherwise: sixteen floats forwards, each loaded and stored in turn. A destination that starts inside the source
  overwrites words not yet read, and `memmove` in its place would change that.

## When the result is an operand

| Operation | The result may be an operand |
| --- | --- |
| `multiply` | yes: both operands are in VU0 registers before the first store |
| `transpose()`, `invert` | yes: both work in a local matrix |
| `invertOrthonormal` | no: it writes the transposed rotation while it reads the source |
| `makeTranslation` | the matrix's own last row may be the vector; elements 0 to 11 are written before it is read |
| `makeScale` | no: the identity is written before the vector is read |
| `preTranslation` | a vector in the last row is read again after each element is written |

## Inverses

- `invert` divides the adjugate by the determinant. Below 1.17549435e-38 in magnitude, the smallest normal float, it
  returns failure and leaves the matrix as it was.
- `invertOrthonormal` transposes the rotation and takes the translation back through it. It assumes unit axes at right
  angles, does not test them, and always returns success.

## Products and alignment

The products run on VU0 ([macros](../../include/dw4/maths/igMatrix44fVu0.h)). `multiplyAlignedPs2` needs all three
matrices 16-byte aligned. `multiply` tests the addresses and loads and stores unaligned matrices through shifted
quadwords. [Source approvals](source-approvals.md) has why these and the copy hold assembly. The other functions are
plain float code under the [EE float rules](action2-timing.md#floating-point-is-not-host-floating-point).
