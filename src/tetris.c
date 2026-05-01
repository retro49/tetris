#include "tetris.h"
#include "matrix2d.h"
#include "safety.h"
#include "util.h"

#include <raylib.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW 4
#define TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL 4

/// some little helper functions
static int32_t raylib_color_to_integer(Color c);
static bool tetris_row_is_full(const element *row, int16_t len);
static bool tetris_row_is_empty(const element *row, int16_t len);
static bool tetris_block_rotation_matrix_zero(tetris *t);

Color tetris_get_color_with_code(tetris_block_kind kind) {
  switch (kind) {
  case TETRIS_BLOCK_KIND_O:
    return RED;
  case TETRIS_BLOCK_KIND_W:
    return GREEN;
  case TETRIS_BLOCK_KIND_S:
    return YELLOW;
  case TETRIS_BLOCK_KIND_I:
    return BLUE;
  case TETRIS_BLOCK_KIND_LL:
    return PINK;
  case TETRIS_BLOCK_KIND_L:
    return MAGENTA;
  case TETRIS_BLOCK_KIND_Z:
    return MAROON;
  }
}

static struct tetris_block_map {
  tetris_block_kind kind;
  bool map[TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW]
          [TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL];
  /// other fields can be declared here
} DEFAULT_TETRIS_MAP[] = {
    {
        .kind = TETRIS_BLOCK_KIND_O,
        .map =
            {
                {true, true, false, false},
                {true, true, false, false},
                {false, false, false, false},
                {false, false, false, false},
            },
    },
    {
        .kind = TETRIS_BLOCK_KIND_W,
        .map =
            {
                {false, true, false, false},
                {true, true, true, false},
                {false, false, false, false},
                {false, false, false, false},
            },
    },
    {
        .kind = TETRIS_BLOCK_KIND_S,
        .map =
            {
                {true, false, false, false},
                {true, true, false, false},
                {false, true, false, false},
                {false, false, false, false},
            },
    },
    {
        .kind = TETRIS_BLOCK_KIND_I,
        .map =
            {
                {true, false, false, false},
                {true, false, false, false},
                {true, false, false, false},
                {true, false, false, false},
            },
    },
    {
        .kind = TETRIS_BLOCK_KIND_LL,
        .map =
            {
                {false, false, true, false},
                {true, true, true, false},
                {false, false, false, false},
                {false, false, false, false},
            },
    },
    {
        .kind = TETRIS_BLOCK_KIND_L,
        .map =
            {
                {true, false, false, false},
                {true, true, true, false},
                {false, false, false, false},
                {false, false, false, false},
            },
    },

    {
        .kind = TETRIS_BLOCK_KIND_Z,
        .map =
            {
                {true, true, false, false},
                {false, true, true, false},
                {false, false, false, false},
                {false, false, false, false},
            },
    },
};

tetris *tetris_new(int16_t r, int16_t c) {
  tetris *t = NULL;
  matrix2d *m = NULL;
  bool **rotation_matrix = NULL;
  int32_t **color = NULL;

  t = (tetris *)malloc(sizeof(tetris));
  if (t == NULL)
    return NULL;

  t->state = TETRIS_STATE_EMPTY;
  t->row = r;
  t->col = c;

  rotation_matrix =
      (bool **)malloc(sizeof(bool *) * TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW);
  if (rotation_matrix == NULL) {
    goto __failure;
  }

  for (int16_t i = 0; i < TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW; i++) {
    *(rotation_matrix + i) =
        (bool *)malloc(sizeof(bool) * TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL);

    if (*(rotation_matrix + i) == NULL) {
      goto __failure;
    }

    memset(*(rotation_matrix + i), 0,
           sizeof(bool) * TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL);
  }

  t->rotation_matrix = rotation_matrix;

  t->block.x = 0;
  t->block.y = 0;
  t->block.mat = NULL;
  t->block.backup_matrix = NULL;

  m = matrix2d_new(r, c);
  if (m == NULL)
    goto __failure;

  t->m = m;

  color = (int32_t **)malloc(sizeof(int32_t *) * r);
  if (color == NULL)
    goto __failure;

  for (int32_t i = 0; i < r; i++) {
    int32_t *row = (int32_t *)malloc(sizeof(int32_t) * c);
    if (row == NULL)
      goto __failure;
    memset(row, 0, sizeof(int32_t) * c);
    *(color + i) = row;
  }

  t->color = color;

  return t;
__failure:
  if (m != NULL)
    matrix2d_free(m);
  if (rotation_matrix != NULL) {
    for (int16_t i = 0; i < TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW; i++) {
      if (*(rotation_matrix + i) != NULL) {
        free(*(rotation_matrix + i));
      }
    }
    free(rotation_matrix);
  }
  if (color != NULL) {
    for (int32_t i = 0; i < r; i++) {
      int32_t *row = *(color + i);
      if (row != NULL)
        free(row);
    }
    free(color);
  }

  if (t != NULL)
    free(t);
  return NULL;
}

void tetris_free(tetris *t) {
  CHECK_NULL(t, return);
  if (t->m != NULL)
    matrix2d_free(t->m);

  if (t->block.mat != NULL)
    matrix2d_free(t->block.mat);

  if (t->block.backup_matrix != NULL)
    matrix2d_free(t->block.backup_matrix);

  if (t->rotation_matrix != NULL) {
    for (int16_t i = 0; i < TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW; i++) {
      if (*(t->rotation_matrix + i) != NULL) {
        free(*(t->rotation_matrix + i));
      }
    }
    free(t->rotation_matrix);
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
  int16_t random_pick = random_value(0, 7);
  bool **tmp_map = NULL;
  // step 1 adding the random block
  if (t->block.mat != NULL)
    matrix2d_free(t->block.mat);
  if (t->block.backup_matrix != NULL)
    matrix2d_free(t->block.backup_matrix);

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
  t->block.backup_matrix = matrix2d_deep_clone(t->block.mat);
  t->block.backup_x = t->block.x;
  t->block.backup_y = t->block.y;
  t->block.kind = DEFAULT_TETRIS_MAP[random_pick].kind;

  for (int16_t i = 0; i < TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW; i++) {
    if (*(tmp_map + i) != NULL)
      free(*(tmp_map + i));
  }
  free(tmp_map);

  return TETRIS_STATE_BLOCK_APPENDED;
}

bool tetris_block_state_can_slide_down(tetris *t) {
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

        element *tetris_row = *(t->m->m + ty);
        element tetris_element = *(tetris_row + tx);
        if (tetris_element.occupied)
          return false;
      }
    }
  }
  return true;
}

bool tetris_block_state_can_slide_side_left(tetris *t) {

  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  int16_t min_block_x = t->block.mat->col;
  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      if ((block_row + j)->occupied) {
        if (min_block_x > j) {
          min_block_x = j;
          break;
        }
      }
    }
  }
  min_block_x += t->block.x;
  if (min_block_x <= 0)
    return false;

  // well this is magic... who knew this could be useful.
  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    // the first occupied element of the block
    int16_t block_x = 0;
    bool shouldCheck = false;
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      if ((block_row + j)->occupied) {
        shouldCheck = true;
        block_x = j;
        goto __collision_check_left;
      }
    }
  __collision_check_left:
    // we have the entire x axis of the occupied block in the grid
    block_x = block_x + t->block.x;
    if (shouldCheck) {
      element *grid_row = *(t->m->m + i + t->block.y);
      element grid_element = *(grid_row + (block_x - 1));
      if (grid_element.occupied)
        return false;
    }
  }

  return true;
}

bool tetris_block_state_can_slide_side_right(tetris *t) {

  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);
  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    int16_t max_col = 0;
    bool shouldCheck = false;
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      if ((block_row + j)->occupied) {
        shouldCheck = true;
        if (max_col < j)
          max_col = j;
      }
    }
    if (max_col + 1 + t->block.x >= t->col)
      return false;
    if (shouldCheck) {
      element *grid_row = *(t->m->m + i + t->block.y);
      element grid_element = *(grid_row + (t->block.x + max_col + 1));
      if (grid_element.occupied)
        return false;
    }
  }

  return true;
}

/// TODO: not finished with the tetris grid x and y axis
bool tetris_block_state_intercept_grid(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  for (int16_t i = 0; i < t->block.mat->row; i++) {
    if (i + t->block.y >= t->row)
      continue;

    element *block_row = *(t->block.mat->m + i);
    element *grid_row = *(t->m->m + i + t->block.y);

    for (int16_t j = 0; j < t->block.mat->col; j++) {
      if (j + t->block.x >= t->col)
        continue;

      element block_element = *(block_row + j);
      element grid_element = *(grid_row + j + t->block.x);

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

  if (!tetris_block_state_can_slide_side_left(t))
    return false;
  t->block.x -= 1;
  return true;
}

bool tetris_block_move_right(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);
  if (!tetris_block_state_can_slide_side_right(t))
    return false;
  t->block.x += 1;
  return true;
}

bool tetris_block_move_down(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);
  if (!tetris_block_state_can_slide_down(t))
    return false;
  t->block.y += 1;
  return true;
}

bool tetris_block_apply_to_grid(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  Color block_color = tetris_get_color_with_code(t->block.kind);
  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    element *grid_row = *(t->m->m + i + t->block.y);
    int32_t *color_row = *(t->color + i + t->block.y);
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      element block_element = *(block_row + j);
      if (block_element.occupied) {
        (grid_row + j + t->block.x)->occupied = true;
        *(color_row + j + t->block.x) = raylib_color_to_integer(block_color);
      }
    }
  }
  return true;
}

bool tetris_clear_full_row(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  for (int16_t i = 0; i < t->row; i++) {
    element *grid_row = *(t->m->m + i);
    int32_t *color_row = *(t->color + i);
    bool is_full = tetris_row_is_full(grid_row, t->col);
    if (tetris_row_is_full(grid_row, t->col)) {
      for (int16_t j = 0; j < t->col; j++) {
        (grid_row + j)->occupied = false;
        *(color_row + j) = 0;
      }
    }
  }
  return true;
}

// rearrenges the whole tetris matrix
bool tetris_order_rows(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  int16_t i = t->row - 1;
  while (i >= 0) {
    element *grid_row = *(t->m->m + i);
    if (tetris_row_is_empty(grid_row, t->col)) {
      i -= 1;
      continue;
    }
    int16_t y = t->row - 1;
    int16_t last_y = i;
    while (y > i) {
      element *check_row = *(t->m->m + y);
      if (tetris_row_is_empty(check_row, t->col)) {
        last_y = y;
      }
      y -= 1;
    }

    if (last_y > i) {
      int32_t *color_prev = *(t->color + i);
      int32_t *color_new = *(t->color + last_y);
      for (int16_t j = 0; j < t->col; j++) {
        (*(t->m->m + last_y) + j)->occupied = (*(t->m->m + i) + j)->occupied;
        (*(t->m->m + i) + j)->occupied = false;
        *(color_new + j) = *(color_prev + j);
        *(color_prev + j) = 0;
      }
      // lets do everything again and again.
      i = t->row;
    }
    i -= 1;
  }
  return true;
}

bool tetris_block_rotate_clockwise(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  if (!tetris_block_rotation_matrix_zero(t))
    return false;

  if (!tetris_block_backup_commit(t))
    return false;

  // the tweak goes here...
  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    int16_t col_dest = (t->block.mat->row - 1) - i;
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      t->rotation_matrix[j][col_dest] = block_row[j].occupied;
      t->block.mat->m[i][j].occupied = false;
    }
  }

  // now lets copy stuff again.
  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      (block_row + j)->occupied = t->rotation_matrix[i][j];
    }
  }

  // it needs more than rotation
  if (!tetris_block_pack(t)) {
    // we restore and then we get the heck out of here.
    (void)tetris_block_backup_restore(t);
    return false;
  }

  // lets calculate the offset of the block if it
  // surpasses the grid width then we adjust it accordingly
  int16_t last_max_occupied_col = -1;
  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_element = *(t->block.mat->m + i);
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      if ((block_element + j)->occupied) {
        if (j > last_max_occupied_col)
          last_max_occupied_col = j;
      }
    }
  }

  if (last_max_occupied_col != -1) {
    if ((t->block.x + last_max_occupied_col) >= t->col) {
      t->block.x = t->block.x - last_max_occupied_col;
    }
  }

  // basically check if the matrix is capable of being
  // in the grid without colliding
  if (tetris_block_state_intercept_grid(t)) {
    (void)tetris_block_backup_restore(t);
    return false;
  }
  // last but not least bound checking

  int16_t max_row = 0;
  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *row = *(t->block.mat->m + i);
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      if ((row + j)->occupied) {
        if (i > max_row)
          max_row = i;
      }
    }
  }

  if ((t->block.y + max_row) > (t->row - 1)) {
    (void)tetris_block_backup_restore(t);
    return false;
  }

  return true;
}

bool tetris_block_pack(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  int16_t min_x = (1 << 15) - 1;
  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *row = *(t->block.mat->m + i);
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      if ((row + j)->occupied == true) {
        if (j < min_x)
          min_x = j;
      }
    }
  }

  // nop, I ain't going to overflow my little block
  if (min_x > t->block.mat->col - 1)
    return false;

  // yeah told you its going to be painful
  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *row = *(t->block.mat->m + i);
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      if ((row + j)->occupied == true) {
        int16_t new_col = j;
        int16_t tmp_x = min_x;
        while (tmp_x > 0) {
          if (j > 0) {
            if ((row + j - 1)->occupied)
              break;
          }
          tmp_x -= 1;
          new_col -= 1;
        }

        if (new_col != j) {
          (row + new_col)->occupied = (row + j)->occupied;
          (row + j)->occupied = false;
        }
      }
    }
  }
  return true;
}

bool tetris_block_backup_commit(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);
  CHECK_NULL(t->block.backup_matrix, return false);

  t->block.backup_x = t->block.x;
  t->block.backup_y = t->block.y;
  return matrix2d_deep_copy(t->block.mat, t->block.backup_matrix) > 0;
}

bool tetris_block_backup_restore(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);
  CHECK_NULL(t->block.backup_matrix, return false);

  t->block.x = t->block.backup_x;
  t->block.y = t->block.backup_y;
  return matrix2d_deep_copy(t->block.backup_matrix, t->block.mat) > 0;
}

int16_t tetris_block_calculate_dropzone(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);
  // I my self is a little bit of a programmer...
  // Honesty this thing works but at this point I have lost
  // control over it.
  // The whole idea of this function is to calculate where 
  // the block lands in the grid without intersecting with 
  // occupied grid elements.

  int16_t last_row = 0;
  int16_t cy = t->block.y;

  while (cy < t->row) {
    for (int16_t i = 0; i < t->block.mat->row; i++) {
      if ((cy + i) < t->row) {
        element *row = *(t->block.mat->m + i);
        for (int16_t j = 0; j < t->block.mat->col; j++) {
          if ((j + t->block.x) < t->col) {
            if ((row + j)->occupied) {
              bool occupied =
                  ((*(t->m->m + (i + cy)) + (j + t->block.x))->occupied);
              if (occupied)
                goto __drop_place;
            }
          }
        }
      }
    }
    cy += 1;
  }

__drop_place:
  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *row = *(t->block.mat->m + i);
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      if ((row + j)->occupied) {
        if (i > last_row)
          last_row = i;
      }
    }
  }
  cy = cy - 1;
  if (cy >= t->row)
    cy = t->row - 1;

  if ((cy + last_row) > (t->row - 1))
    cy = (t->row - 1) - last_row;

  if (cy < 0)
    cy = last_row;

  t->block.dropzone = cy;
  return cy;
}

bool tetris_block_drop_down(tetris *t) {
  CHECK_NULL(t, return false);
  CHECK_NULL(t->m, return false);
  CHECK_NULL(t->block.mat, return false);

  t->block.y = t->block.dropzone;
  return true;
}

static int32_t raylib_color_to_integer(Color c) {
  int32_t color = 0;
  color |= c.r;
  color <<= COLOR_BIT_SHIFT_BLUE;
  color |= c.g;
  color <<= COLOR_BIT_SHIFT_BLUE;
  color |= c.b;
  color <<= COLOR_BIT_SHIFT_BLUE;
  color |= c.a;
  return color;
}

static bool tetris_row_is_full(const element *row, int16_t len) {
  bool is_full = true;
  for (int16_t i = 0; i < len; i++)
    is_full = is_full && (row + i)->occupied;

  return is_full;
}

static bool tetris_row_is_empty(const element *row, int16_t len) {
  for (int16_t i = 0; i < len; i++) {
    if ((row + i)->occupied)
      return false;
  }
  return true;
}

static bool tetris_row_has_element(const element *row, int16_t len) {
  for (int16_t i = 0; i < len; i++) {
    if ((row + i)->occupied)
      return true;
  }
  return false;
}

/// sets the rotation matrix for the block to zero, you know cleaning stuff
static bool tetris_block_rotation_matrix_zero(tetris *t) {
  for (int16_t i = 0; i < TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW; i++) {
    if (*(t->rotation_matrix + i) == NULL)
      return false;
    memset(*(t->rotation_matrix + i), 0,
           sizeof(bool) * TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL);
  }
  return true;
}
