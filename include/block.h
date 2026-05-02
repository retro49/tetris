#ifndef __TETRIS_BLOCK_H
#define __TETRIS_BLOCK_H

#include "matrix2d.h"

#define TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW 4
#define TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL 4

typedef enum tetris_block_kind {
  TETRIS_BLOCK_KIND_O,
  TETRIS_BLOCK_KIND_W,
  TETRIS_BLOCK_KIND_S,
  TETRIS_BLOCK_KIND_I,
  TETRIS_BLOCK_KIND_LL,
  TETRIS_BLOCK_KIND_L,
  TETRIS_BLOCK_KIND_Z,
} tetris_block_kind;

/// A base structure for holding block property
/// Such as its kind and the map of a block
typedef struct tetris_block_map {
  tetris_block_kind kind;
  bool map[TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW]
          [TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL];
  /// other fields can be declared here
} tetris_block_map;

typedef struct base_block {
  matrix2d *mat;
  matrix2d *backup_matrix;
  bool **rotation_matrix;
  bool **block_map;
  int16_t row;
  int16_t col;
  int16_t x;
  int16_t y;
  int16_t backup_x;
  int16_t backup_y;
  int16_t dropzone;
  tetris_block_kind kind;
} base_block;

base_block *base_block_new(int16_t row, int16_t col);

void base_block_free(base_block *);

bool base_block_rotation_matrix_zero(base_block *);
/// commit a backup matrix from the mat to backup_matrix
bool base_block_backup_commit(base_block *);
/// restore the backup matrix
bool base_block_backup_restore(base_block *);
/// packs the block to the left and top and its going to be painful
bool base_block_pack(base_block *);
/// copy the given block map the block matrix
bool base_block_copy_map_to_matrix(base_block *block);
#endif
