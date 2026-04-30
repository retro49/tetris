#ifndef __TETRIS_H
#define __TETRIS_H

#include "matrix2d.h"
#include <raylib.h>
#include <stdint.h>

#define COLOR_BIT_RED 0xff000000
#define COLOR_BIT_GREEN 0x00ff0000
#define COLOR_BIT_BLUE 0x0000ff00
#define COLOR_BIT_ALPHA 0x000000ff

#define COLOR_BIT_SHIFT_RED 0x18
#define COLOR_BIT_SHIFT_GREEN 0x10
#define COLOR_BIT_SHIFT_BLUE 0x08
#define COLOR_BIT_SHIFT_ALPHA 0x00

typedef enum tetris_block_kind {
  TETRIS_BLOCK_KIND_O,
  TETRIS_BLOCK_KIND_W,
  TETRIS_BLOCK_KIND_S,
  TETRIS_BLOCK_KIND_I,
  TETRIS_BLOCK_KIND_LL,
  TETRIS_BLOCK_KIND_L,
  TETRIS_BLOCK_KIND_Z,
} tetris_block_kind;

typedef enum tetris_state {
  TETRIS_STATE_ERROR = -1,
  TETRIS_STATE_EMPTY = 0,
  TETRIS_STATE_FULL = 1,
  TETRIS_STATE_BLOCK_APPENDED,
  TETRIS_STATE_INSUFFICIENT,
  TETRIS_STATE_SLIDING,
} tetris_state;

typedef struct tetris {
  matrix2d *m;
  /// the amount of rows for the matrix
  int16_t row;
  /// the amount of columns for the matrix
  int16_t col;

  /// the blocks status that is currently running
  struct {
    int16_t x;
    int16_t y;
    matrix2d *mat;
    matrix2d *backup_matrix;
    int16_t backup_x;
    int16_t backup_y;
    tetris_block_kind kind;
    int16_t dropzone;
  } block;

  tetris_state state;

  /// rotation matrix for the block
  bool **rotation_matrix;
  /// color for the tetris
  int32_t **color;

} tetris;

/// create new tetris
tetris *tetris_new(int16_t r, int16_t c);
// TODO: Working on this one
tetris_state tetris_add_block(tetris *);

/// Helper functions for detecting the current
/// status of the grid and block
/// Checks if the current block can slide down in the grid
bool tetris_block_state_can_slide_down(tetris *);
/// Checks if the current block can slide to the left side
bool tetris_block_state_can_slide_side_left(tetris *);
/// Checks if the current block can slide to the right side
bool tetris_block_state_can_slide_side_right(tetris *);
/// Checks if there is any interception between the tetris grid
/// and block elements
bool tetris_block_state_intercept_grid(tetris *);
/// rotates the tetris block clockwise
bool tetris_block_rotate_clockwise(tetris *);
/// packs the block to the left and top and its going to be painful
bool tetris_block_pack(tetris *);

/// moves the block to the left
bool tetris_block_move_left(tetris *);
/// moves the block to the right
bool tetris_block_move_right(tetris *);
/// moves the block down in the grid
bool tetris_block_move_down(tetris *);
/// takes the block and applies it to the grid
bool tetris_block_apply_to_grid(tetris *);

/// clears any grid column that is occupied fully along column
bool tetris_clear_full_row(tetris *);
/// orders the grid row which means
bool tetris_order_rows(tetris *);

/// commit a backup matrix from the mat to backup_matrix
bool tetris_block_backup_commit(tetris *);
/// restore the backup matrix
bool tetris_block_backup_restore(tetris *);
/// calculates the block final y drop axis
int16_t tetris_block_calculate_dropzone(tetris *);
/// drop down the tetris down until it can't
bool tetris_block_drop_down(tetris *);
/// returns raylib color type from given block kind
Color tetris_get_color_with_code(tetris_block_kind kind);

#endif
