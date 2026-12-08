# Code style

## Files

- Procedures of a source file are defined in the order of their addresses:
  the compiler places the procedures of a file in the order of their
  definitions.
- Each procedure starts with a metadata comment, separated from the
  definition by a blank line. A procedure of several modules lists each
  module with its address:

  ```cpp
  /*
  * Module:                 rOpenGL.dll
  * Entry point:            0x1000354D
  * Module:                 Blade.exe
  * Entry point:            0x00404CFD
  * VC++ mangling:          ??0B_Matrix@@QAE@N@Z
  */

  B_Matrix::B_Matrix(double scale)
  {
      ...
  }
  ```

- Procedures are separated by two blank lines.
- Unknown code between two procedures (procedures which are not
  reconstructed and not declared yet) is marked by a block of dots:

  ```cpp
  /*
  ................................................................................
  ................................................................................
  ................................................................................
  ................................................................................
  */
  ```

- A declared but not reconstructed procedure is a stub excluded from the
  native build. The lines `#ifndef BLD_NATIVE` and `#endif` stand for blank
  lines: the metadata comment is followed by `#ifndef BLD_NATIVE` without a
  blank line, and `#endif` with one blank line separates the stub from the
  next procedure, a definition or a block of dots instead of two blank
  lines:

  ```cpp
  /*
  * Module:                 Blade.exe
  * Entry point:            0x0040A375
  * VC++ mangling:          ??D@YA?AVB_Vector@@NABV0@@Z
  */
  #ifndef BLD_NATIVE
  B_Vector operator *(double c, const B_Vector &v)
  {
      return v;
  }
  #endif

  /*
  * Module:                 Blade.exe
  * Entry point:            0x0040A3D1
  ```

  The lines of a stub which becomes a definition are replaced by blank
  lines.

- A procedure is defined in the source file of its module in the binary:
  the code of a source file is contiguous, so a procedure placed between
  procedures of `OctTree.cpp` belongs to `OctTree.cpp` even if it is a
  method of another class (`B_BoundingBox::CollectIntersectingSectors`).
- Lines don't have trailing spaces, a file ends with a newline.
- A header starts with `#pragma once` followed by a blank line, not with
  an include guard (`#ifndef NAME_H`, `#define NAME_H` ...
  `#endif /* NAME_H */`). `include/export.h` has neither: it is included
  several times on purpose and defines `LIB_EXP` by `BUILD_LIB` of each
  including file.

## Layout

- Indentation is 4 spaces.
- Opening braces are on separate lines.
- There is no `;` after the closing brace of a function.
- Bodies of `if`, `else`, `for` and `while` are always in braces, also a
  single statement:

  ```cpp
  if (map.size == 0)
  {
      return nullptr;
  }
  for (unsigned int i = 0; i < map.size; i++)
  {
      sectorList->Append(map[i]);
  }
  ```

- Labels of `switch` are indented once more than the braces of `switch`,
  the statements of a label once more than the label. A block after a
  label has its braces at the level of the label. The block is written
  only to declare variables: the statements of a label without
  declarations have no braces:

  ```cpp
  switch (uMsg)
  {
      case WM_ACTIVATE:
          this->ProcessEvents();
          break;
      case WM_SIZING:
      {
          PRECT rect = reinterpret_cast<PRECT>(lParam);
          this->Resize(rect);
          break;
      }
      default:
          break;
  }
  ```

- Declarations inside `extern "C" {` are not indented:

  ```cpp
  #ifdef __cplusplus
  extern "C" {
  #endif

  LIB_EXP int SetBloodLevel(int blood_level);
  ```

- There are no blank lines inside procedures, including empty bodies and
  lines before `return`:

  ```cpp
  LeafNode::~LeafNode()
  {
  }
  ```

- `&` and `*` are attached to names, not to types:
  `const B_Vector &that`, `B_MapSector *sector`,
  `B_IDataFile &operator >>(B_IDataFile &file, B_Matrix &matrix)`.
  Types without names are separated from them:
  `static_cast<B_PersonEntity *>(entity)`, `B_Array<void *>`,
  `SetBits(int, int, const char *, const char *)`.
- Initializer lists start with `:` on a separate line, each initializer is
  on its own line:

  ```cpp
  B_BoundingBox::B_BoundingBox(
      const B_Vector &minCoords,
      const B_Vector &maxCoords
  )
  :
      minCoords(minCoords),
      maxCoords(maxCoords)
  {
  }
  ```

## Long lines

Lines are not longer than 80 characters. Long lines are wrapped this way:

- Parameters of a definition are on separate lines, `)` is on its own line:

  ```cpp
  void B_OctantNode::CollectSectorsInBox(
      const B_BoundingBox &bb,
      B_OctTreeSectorsList *outList,
      double halfSize
  )
  ```

- A long condition is between `(` and `)` on their own lines, it is broken
  after `&&` and `||`:

  ```cpp
  if (
      this->elements[i]->lastQueryId != gbl_oct_tree_query_id &&
      this->elements[i]->isActive != 0
  )
  ```

- A long assignment is broken after `=`, the value is indented:

  ```cpp
  octantNode->children[0] =
      BuildNode(outBuffer, sizeThreshold, childBoundingBox);
  ```

  An assigned call whose arguments don't fit into the line after `=` either
  is wrapped inside its brackets, `x = Call(`, like a returned call. It is
  broken after `=` only if `x = Call(` itself doesn't fit (`tools/style.py`,
  rule `assign`):

  ```cpp
  hr = gbl_player_info.dp_interface->SetPlayerData(
      gbl_player_info.dpid,
      player_name,
      lstrlenA(player_name),
      DPSET_GUARANTEED
  );
  ```

- A long returned binary expression is wrapped like an assigned value:
  `return` is alone on its line, the expression is indented. A returned
  call is wrapped inside its brackets, `return sqrt(`:

  ```cpp
  return
      this->pyOnEnter == nullptr &&
      this->pyOnLeave == nullptr &&
      this->pyOnHit == nullptr;
  ```

- A long binary expression has an operand on each line, the operator is at
  the end of the line. The operands of an expression starting on its own
  line, the value of an assignment, the expression of `return` or the
  content of brackets, are at one level:

  ```cpp
  out.x =
      v.x * matrix.m[0][0] +
      v.y * matrix.m[1][0] +
      v.z * matrix.m[2][0] +
      matrix.m[3][0];
  ```

  The continuation lines of an operand of another expression, of an
  expression statement and of an argument of a call are indented once
  more: they are told from the next operands, statements and arguments:

  ```cpp
  if (
      static_cast<unsigned int>(position) > this->cacheBlockStartPos &&
      static_cast<unsigned int>(position) <
          this->cacheBlockStartPos + OFILE_CACHE_SIZE
  )
  ```

- A long expression in brackets is between `(` and `)` on their own lines.
  Its operands are not indented once more: the brackets indent them, like
  a condition.
- An operand of a long arithmetic expression which is an expression of
  another operator and doesn't fit into a line is put in brackets on their
  own lines too, even if the priorities don't need them. Its operands are
  at one level then, the same parts are wrapped the same way:

  ```cpp
  double cosHalf =
      1.0 /
      (
          (
              (
                  (this->x * axis.x + this->y * axis.y + this->z * axis.z) /
                  this->w
              ) *
              (
                  (this->x * axis.x + this->y * axis.y + this->z * axis.z) /
                  this->w
              )
          ) +
          1.0
      );
  ```

  Operands of `&&` and `||` of a long condition aren't put in brackets.

- Arguments of a long call are on separate lines, `)` or `);` is on its own
  line:

  ```cpp
  this->children[0]->CollectSectorsInBox(
      childBoundingBox,
      outList,
      childHalfSize
  );
  ```

## Expressions

- Fields and methods of the object are accessed with explicit `this->`:
  `this->children[i] = nullptr;`.
- Pointers are compared with `nullptr` explicitly:
  `this->children[0] != nullptr`, not `this->children[0]`.
- Floating point literals have a fractional part: `0.0`, `1.0`, `0.5f`.
- Conversions of `float` to `double` and of `double` to `float` are
  implicit: `sqrt(x * x)` of a `float` x, a `double` value assigned to a
  `float` variable or field, initializing it or returned as `float`,
  `this->x = sinHalf * axis.x;`, not
  `this->x = static_cast<float>(sinHalf * axis.x);`. A cast inside an
  expression changes the type of the operation and stays.
- A division as an operand of a multiplication is in brackets on both
  sides: `(x / w) * (y / w)`, `((a + b - 1) / c) * c`, not
  `x / w * (y / w)`. Brackets of other operators of the same priority are
  written only where the order of evaluation needs them: `a + (b - c)`,
  `a * b / c`.
- Loop counters are incremented with postfix `i++`.
- Nested `if` statements without `else` are merged with `&&`:
  `if (bb.minCoords.z < 10.0 && this->children[0] != nullptr)`.
