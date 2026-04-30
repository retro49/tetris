#ifndef __TETRIS_MATRIX_2D_H
#define __TETRIS_MATRIX_2D_H

#include <stdbool.h>
#include <stdint.h>

/// A single element for matrix 2d
/// This structure stores a necessary information about
/// the current state of a single element in a matrix.
typedef struct element {
  /// the y axis (row) of the element in the matrix
  int16_t row;
  /// the x axis (column) of the element in the matrix
  int16_t col;
  /// A flag for identifying if the element is 0 or not
  bool occupied;
} element;

typedef struct matrix2d {
  element **m;
  int16_t row;
  int16_t col;
} matrix2d;

matrix2d *matrix2d_new(int16_t r, int16_t c);
matrix2d *matrix2d_new_from_map(bool **map, int16_t r, int16_t c);
matrix2d *matrix2d_deep_clone(const matrix2d *);
int32_t matrix2d_deep_copy(const matrix2d *src, matrix2d *dest);
void matrix2d_zero(matrix2d *);
void matrix2d_free(matrix2d *);

#endif
