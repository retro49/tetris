#include "matrix2d.h"
#include "safety.h"

#include <stdlib.h>

matrix2d *matrix2d_new(int16_t r, int16_t c) {

  matrix2d *m = NULL;
  m = (matrix2d *)malloc(sizeof(matrix2d));
  CHECK_NULL(m, return NULL);

  m->row = r;
  m->col = c;

  m->m = (element **)malloc(sizeof(element *) * m->row);
  // XXX: this is a tricky macro, if the braces are gone then it will break
  CHECK_NULL(m->m, {
    free(m);
    return NULL;
  });

  for (int16_t i = 0; i < m->row; i++) {
    element *cols = (element *)malloc(sizeof(element) * m->col);
    if (cols == NULL) {
      // only clear elements until allocated
      for (int16_t j = 0; j < i; j++) {
        if (*(m->m + j) != NULL) {
          free(*(m->m + j));
        }
      }
      free(m->m);
      free(m);
      return NULL;
    }

    for (int16_t j = 0; j < m->col; j++) {
      (cols + j)->col = i;
      (cols + j)->row = j;
      (cols + j)->occupied = false;
    }

    *(m->m + i) = cols;
  }
  return m;
}

/// A simple 2d matrix constructor specialzied for block creation
matrix2d *matrix2d_new_from_map(bool **map, int16_t r, int16_t c) {
  CHECK_NULL(map, return NULL);
  matrix2d *m = NULL;

  m = matrix2d_new(r, c);
  CHECK_NULL(m, return NULL);

  // iterate over the map and adjust the flags
  for (int16_t i = 0; i < r; i++) {
    for (int16_t j = 0; j < c; j++) {
      // just copy the content of map to the matrix
      (*(m->m + i) + j)->occupied = *(*(map + i) + j);
    }
  }
  return m;
}

void matrix2d_free(matrix2d *m) {
  CHECK_NULL(m, return);
  CHECK_NULL(m->m, {
    free(m);
    return;
  });

  for (int16_t i = 0; i < m->row; i++) {
    element *row = *(m->m + i);
    if (row != NULL) {
      free(row);
    }
  }
  free(m->m);
  free(m);
}

matrix2d *matrix2d_deep_clone(const matrix2d *src) {
  CHECK_NULL(src, return NULL);
  CHECK_NULL(src->m, return NULL);

  matrix2d *m = NULL;
  m = matrix2d_new(src->row, src->col);
  CHECK_NULL(m, return NULL);
  for (int16_t i = 0; i < src->row; i++) {
    element *src_row = *(src->m + i);
    element *deep_row = *(m->m + i);
    for (int16_t j = 0; j < src->col; j++) {
      (deep_row + j)->occupied = (src_row + j)->occupied;
      (deep_row + j)->row = (src_row + j)->row;
      (deep_row + j)->col = (src_row + j)->col;
    }
  }
  return m;
}

int32_t matrix2d_deep_copy(const matrix2d *src, matrix2d *dest) {
  CHECK_NULL(src, return 0);
  CHECK_NULL(src->m, return 0);
  CHECK_NULL(dest, return 0);
  CHECK_NULL(dest->m, return 0);
  /// now we do some dimension test
  if (src->col != dest->col || src->row != dest->row)
    return 0;
  int32_t copy = 0;
  for (int16_t i = 0; i < src->row; i++) {
    element *src_row = *(src->m + i);
    element *dst_row = *(dest->m + i);
    for (int16_t j = 0; j < src->col; j++) {
      (dst_row + j)->occupied = (src_row + j)->occupied;
      (dst_row + j)->row = (src_row + j)->row;
      (dst_row + j)->col = (src_row + j)->col;
      copy += 1;
    }
  }
  return copy;
}

/// zero the entire matrix including the rows and columns
void matrix2d_zero(matrix2d *m) {
  // unused but useful for later cases
  CHECK_NULL(m, return);
  CHECK_NULL(m->m, return);
  for (int16_t i = 0; i < m->row; i++) {
    element *row = *(m->m + i);
    for (int16_t j = 0; j < m->col; j++) {
      (row + j)->row = 0;
      (row + j)->col = 0;
      (row + j)->occupied = false;
    }
  }
}
