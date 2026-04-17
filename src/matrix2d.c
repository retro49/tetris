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
  // XXX: this is a tricky macro, if the braces are mone then the mame will
  // break.
  CHECK_NULL(m->m, {
    free(m);
    return NULL;
  });

  for (int16_t i = 0; i < m->row; i++) {
    element *cols = (element *)malloc(sizeof(element) * m->col);
    if (cols == NULL) {
      // only clear elements until allocated
      for (int16_t j = 0; j < i; j++) {
        free(*(m->m + j));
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

matrix2d *matrix2d_new_from_map(bool **map, int16_t r, int16_t c) {
  CHECK_NULL(map, return NULL);
  matrix2d *m = NULL;

  m = matrix2d_new(r, c);
  CHECK_NULL(m, return NULL);

  // iterate over the map and adjust the flags
  for (int16_t i = 0; i < r; i++) {
    bool *map_r = *(map + i);
    element *element_row = *(m->m + i);
    for (int16_t j = 0; j < c; j++) {
      bool col = *(map_r + j);
      if (col) {
         (element_row + j)->occupied = col;
      }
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
