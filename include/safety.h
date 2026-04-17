#ifndef __TETRIS_SAFETY_H
#define __TETRIS_SAFETY_H

/// Checks if a provided pointer is NULL or not
/// If the given pointer is NULL then is returns the expression from the scope
#define CHECK_NULL(PTR, EXPRESSION)                                            \
  if (PTR == NULL)                                                             \
    EXPRESSION;

/// Checks if a matrix is null or not even
/// the elements of the matrix
#define CHECK_NULL_MATRIX2D(M, EXPRESSION)                                     \
  if (M == NULL)                                                               \
    EXPRESSION;                                                                \
  if (M->m == NULL)                                                            \
    EXPRESSION;
#endif
