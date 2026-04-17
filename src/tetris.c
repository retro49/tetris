#include "tetris.h"
#include "matrix2d.h"
#include "safety.h"
#include <stdlib.h>
#include <time.h>

int random_value(int min, int max) {
  int value = 0;
  srand(time(NULL));
  value = rand();
  for (int n = 0; n != 20; ++n) {
    int x = max + 1;
    while (x > max)
      x = min + rand() / ((RAND_MAX + 1u) / max); // Note: 1+rand()%6 is biased
  }
  return value;
}

#define TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW 4
#define TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL 4

struct tetris_block_map {
  bool map[TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW]
          [TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL];
  /// other fields can be declared here
} DEFAULT_TETRIS_MAP[] = {
    {
        .map =
            {
                {true, true, false, false},
                {true, true, false, false},
                {false, false, false, false},
                {false, false, false, false},
            },
    },
    {
        .map =
            {
                {false, true, false, false},
                {true, true, true, false},
                {false, false, false, false},
                {false, false, false, false},
            },
    },
};

tetris *tetris_new(int16_t r, int16_t c) {
  tetris *t = NULL;
  matrix2d *m = NULL;

  t = (tetris *)malloc(sizeof(tetris));
  t->state = TETRIS_STATE_EMPTY;
  t->row = r;
  t->col = c;

  t->block.x = 0;
  t->block.y = 0;
  t->block.mat = NULL;

  m = matrix2d_new(r, c);
  CHECK_NULL(m, {
    free(t);
    return NULL;
  });

  t->m = m;
  return t;
}

void tetris_free(tetris *t) {
  CHECK_NULL(t, return);
  if (t->m != NULL) {
    matrix2d_free(t->m);
  }
  if (t->block.mat != NULL) {
    matrix2d_free(t->block.mat);
  }
  free(t);
}

tetris_state tetris_add_block(tetris *t) {
  CHECK_NULL(t, return TETRIS_STATE_ERROR);
  // now right here is where we add the blocks
  // Adding block algorithm:
  // - First we need to have a random block structure (the matrix) of the block
  // - Once we got the block structure matrix, set the column of the block in
  // the tetris based on the width of the tetris and the width of the matrix
  // - Row is 0
  // - State is block appended

  // for now lets assume the random pick is 0
  // since it is the only map we have
  int16_t random_pick = 0;
  // step 1 adding the random block
  if (t->block.mat != NULL)
    matrix2d_free(t->block.mat);

  matrix2d *random_matrix = matrix2d_new_from_map(
      (bool **)DEFAULT_TETRIS_MAP[random_pick].map,
      TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW, TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL);
  if (random_matrix == NULL) {
    return TETRIS_STATE_ERROR;
  }
  // adjust the current x and y axis for the block in the tetris
  // of course y is going to be 0
  // set x to be the center
  t->block.y = 0;
  t->block.x = (t->col - random_matrix->col) / 2;
  t->block.mat = random_matrix;
  return TETRIS_STATE_BLOCK_APPENDED;
}

bool tetris_state_block_can_slide_down(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      element block_col = *(block_row + j);
      if (block_col.occupied) {
        int16_t ty = i + t->block.y + 1;
        int16_t tx = j + t->block.x;
        element tetris_element = *(*(t->m->m + ty) + tx);
        if (ty >= t->row || tetris_element.occupied)
          return false;
      }
    }
  }
  return true;
}

bool tetris_state_block_can_slide_side_left(tetris *t) {

  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);
  // for each row get the first
  for (int16_t i = 0; i < t->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    element block_element = {0};
    int16_t x = 0;

    for (int16_t j = 0; j < t->col; j++) {
      block_element = *(block_row + j);
      if (block_element.occupied)
        goto collision_check_left;
    }
  collision_check_left:
    x = (block_element.col + t->block.x) - 1;
    if (x <= 0)
      return false;
    element *grid_row = *(t->m->m + i);
    if ((grid_row + x)->occupied)
      return false;
  }

  return true;
}

bool tetris_state_block_can_slide_side_right(tetris *t) {

  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  for (int16_t i = 0; i < t->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    element *grid_row = *(t->m->m + i);

    int16_t col_max = 0;
    for (int16_t j = 0; j < t->col; j++) {
      element block_element = *(block_row + j);
      if (block_element.occupied) {
        if (col_max < j)
          col_max = j;
      }
    }

    col_max = col_max + t->block.x + 1;

    if (col_max >= t->col)
      return false;

    if ((grid_row + col_max)->occupied)
      return false;
  }

  return true;
}

bool tetris_state_block_intercept_grid(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  for (int16_t i = 0; i < t->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    element *grid_row = *(t->m->m + i);
    for (int16_t j = 0; j < t->col; j++) {
      element block_element = *(block_row + j);
      element grid_element = *(grid_row + j);
      if (block_element.occupied && grid_element.occupied)
        return true;
    }
  }
  return false;
}
