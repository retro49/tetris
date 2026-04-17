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

/// XXX: Looks like a trash but it works... Plus I am gonna need verification
/// for adjusting the current state of the tetris, error and append is not
/// good enough even if there are multiple other variables of state I am not
/// using them for some reason.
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
  int16_t random_pick = 1;
  bool **tmp_map = NULL;
  // step 1 adding the random block
  if (t->block.mat != NULL)
    matrix2d_free(t->block.mat);

  tmp_map = malloc(sizeof(bool *) * TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW);
  if (tmp_map == NULL) {
    return TETRIS_STATE_ERROR;
  }

  for (int16_t i = 0; i < TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW; i++) {
    *(tmp_map + i) = malloc(sizeof(bool) * TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL);
    if (*(tmp_map + i) == NULL) {
      // I know, inner loop with shadow iterator... crazy stuff.
      for (int16_t i = 0; i < TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW; i++) {
        if (*(tmp_map + i) != NULL)
          free(*(tmp_map + i));
      }
      return TETRIS_STATE_ERROR;
    }
  }

  for (int16_t i = 0; i < TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW; i++) {
    bool *tmp_map_row = *(tmp_map + i);
    for (int16_t j = 0; j < TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL; j++) {
      *(tmp_map_row + j) = DEFAULT_TETRIS_MAP[random_pick].map[i][j];
    }
  }

  matrix2d *random_matrix =
      matrix2d_new_from_map(tmp_map, TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW,
                            TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL);
  if (random_matrix == NULL) {
    return TETRIS_STATE_ERROR;
  }

  t->block.y = 0;
  t->block.x = (t->col - random_matrix->col) / 2;
  t->block.mat = random_matrix;

  for (int16_t i = 0; i < TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW; i++) {
    if (*(tmp_map + i) != NULL)
      free(*(tmp_map + i));
  }
  free(tmp_map);

  return TETRIS_STATE_BLOCK_APPENDED;
}

/// FIXME: Well this aint working defintely.
bool tetris_state_block_can_slide_down(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_row = *(t->block.mat->m + i);

    for (int16_t j = 0; j < t->block.mat->col; j++) {
      element block_col = *(block_row + j);

      if (block_col.occupied) {
        int16_t tx = j + t->block.x;
        int16_t ty = i + t->block.y + 1;

        if (ty >= t->row)
          return false;
        // element *tetris_row = *(t->m->m + (i + t->block.y));
        // element tetris_element = *(tetris_row + j + t->block.x);

        element *tetris_row = *(t->m->m + ty);
        element tetris_element = *(tetris_row + tx);
        if (tetris_element.occupied)
          return false;

        // element tetris_element = *(*(t->m->m + ty) + tx);
        // if (tetris_element.occupied)
        //   return false;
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
  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    element block_element = {0};
    int16_t x = 0;

    for (int16_t j = 0; j < t->block.mat->col; j++) {
      block_element = *(block_row + j);
      if (block_element.occupied)
        goto collision_check_left;
    }
  collision_check_left:
    x = (block_element.col + t->block.x) - 1;
    if (x < 0)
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

  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    element *grid_row = *(t->m->m + i);

    int16_t col_max = 0;
    for (int16_t j = 0; j < t->block.mat->col; j++) {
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

/// TODO: not finished with the tetris grid x and y axis
bool tetris_state_block_intercept_grid(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    element *grid_row = *(t->m->m + i);
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      element block_element = *(block_row + j);
      element grid_element = *(grid_row + j);
      if (block_element.occupied && grid_element.occupied)
        return true;
    }
  }
  return false;
}

bool tetris_block_move_left(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  if (!tetris_state_block_can_slide_side_left(t))
    return false;
  t->block.x -= 1;
  return true;
}

bool tetris_block_move_right(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);
  if (!tetris_state_block_can_slide_side_right(t))
    return false;
  t->block.x += 1;
  return true;
}

bool tetris_block_move_down(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);
  if (!tetris_state_block_can_slide_down(t))
    return false;
  t->block.y += 1;
  return true;
}

bool tetris_block_apply_to_grid(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    element *grid_row = *(t->m->m + i + t->block.y);
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      element block_element = *(block_row + j);
      if (block_element.occupied) {
        (grid_row + j + t->block.x)->occupied = true;
      }
    }
  }
  return true;
}
