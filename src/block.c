#include "block.h"
#include "matrix2d.h"
#include "safety.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

base_block *base_block_new(int16_t row, int16_t col) {
  base_block *block = NULL;
  matrix2d *mat = NULL;
  matrix2d *backup_matrix = NULL;
  bool **rotation_matrix = NULL;
  bool **block_map = NULL;

  block = malloc(sizeof(base_block));
  if (block == NULL)
    goto __failure;

  mat = matrix2d_new(row, col);
  if (mat == NULL)
    goto __failure;
  block->mat = mat;

  backup_matrix = matrix2d_deep_clone(block->mat);
  if (backup_matrix == NULL)
    goto __failure;
  block->backup_matrix = backup_matrix;

  rotation_matrix = (bool **)malloc(sizeof(bool *) * row);
  if (rotation_matrix == NULL)
    goto __failure;

  for (int16_t i = 0; i < row; i++) {
    *(rotation_matrix + i) = (bool *)malloc(sizeof(bool) * col);

    if (*(rotation_matrix + i) == NULL)
      goto __failure;

    memset(*(rotation_matrix + i), 0, sizeof(bool) * col);
  }

  block->rotation_matrix = rotation_matrix;

  block_map = malloc(sizeof(bool *) * row);
  if (block_map == NULL)
    goto __failure;

  for (int16_t i = 0; i < row; i++) {
    *(block_map + i) = malloc(sizeof(bool) * col);

    if (*(block_map + i) == NULL) {
      for (int16_t x = 0; x < i; x++) {
        if (*(block_map + x) != NULL)
          free(*(block_map + i));
      }
      goto __failure;
    }
    memset(*(block_map + i), 0, sizeof(bool) * col);
  }
  block->block_map = block_map;

  block->row = row;
  block->col = col;
  block->x = 0;
  block->y = 0;
  block->backup_x = 0;
  block->backup_y = 0;
  block->dropzone = 0;
  block->kind = TETRIS_BLOCK_KIND_O; // this should not be forced, it must be
                                     // changed later.

  return block;
__failure:
  if (mat != NULL)
    matrix2d_free(mat);

  if (backup_matrix != NULL)
    matrix2d_free(backup_matrix);

  if (rotation_matrix != NULL) {
    for (int16_t i = 0; i < row; i++) {
      if (*(rotation_matrix + i) != NULL) {
        free(*(rotation_matrix + i));
      }
    }
    free(rotation_matrix);
  }

  if (block_map != NULL) {
    for (int16_t i = 0; i < row; i++) {
      if (*(block_map + i) != NULL) {
        free(*(block_map + i));
      }
    }
    free(block_map);
  }

  if (block != NULL)
    free(block);
  return NULL;
}

void base_block_free(base_block *block) {
  if (block == NULL)
    return;

  if (block->mat != NULL)
    matrix2d_free(block->mat);

  if (block->backup_matrix != NULL)
    matrix2d_free(block->backup_matrix);

  if (block->rotation_matrix != NULL) {
    for (int16_t i = 0; i < block->row; i++) {
      if (*(block->rotation_matrix + i) != NULL) {
        free(*(block->rotation_matrix + i));
      }
    }
    free(block->rotation_matrix);
  }

  if (block->block_map != NULL) {
    for (int16_t i = 0; i < block->row; i++) {
      if (*(block->block_map + i) != NULL) {
        free(*(block->block_map + i));
      }
    }
    free(block->block_map);
  }

  if (block != NULL)
    free(block);
}

/// sets the rotation matrix for the block to zero, you know cleaning stuff
bool base_block_rotation_matrix_zero(base_block *b) {
  for (int16_t i = 0; i < b->row; i++) {
    if (*(b->rotation_matrix + i) == NULL)
      return false;
    memset(*(b->rotation_matrix + i), 0, sizeof(bool) * b->col);
  }
  return true;
}

bool base_block_backup_commit(base_block *block) {
  CHECK_NULL(block->mat, return false);
  CHECK_NULL(block->backup_matrix, return false);

  block->backup_x = block->x;
  block->backup_y = block->y;
  return matrix2d_deep_copy(block->mat, block->backup_matrix) > 0;
}

bool base_block_backup_restore(base_block *block) {
  CHECK_NULL(block->mat, return false);
  CHECK_NULL(block->backup_matrix, return false);

  block->x = block->backup_x;
  block->y = block->backup_y;
  return matrix2d_deep_copy(block->backup_matrix, block->mat) > 0;
}

bool base_block_pack(base_block *block) {

  CHECK_NULL(block->mat, return false);

  int16_t min_x = (1 << 15) - 1;
  for (int16_t i = 0; i < block->mat->row; i++) {
    element *row = *(block->mat->m + i);
    for (int16_t j = 0; j < block->mat->col; j++) {
      if ((row + j)->occupied == true) {
        if (j < min_x)
          min_x = j;
      }
    }
  }

  // nop, I ain't going to overflow my little block
  if (min_x > block->mat->col - 1)
    return false;

  // yeah told you its going to be painful
  for (int16_t i = 0; i < block->mat->row; i++) {
    element *row = *(block->mat->m + i);
    for (int16_t j = 0; j < block->mat->col; j++) {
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

bool base_block_copy_map_to_matrix(base_block *block) {
  CHECK_NULL(block, return false);
  CHECK_NULL(block->mat, return false);
  CHECK_NULL(block->block_map, return false);

  for (int16_t i = 0; i < block->mat->row; i++) {
    for (int16_t j = 0; j < block->mat->col; j++) {
      if ((*(block->block_map + i) != NULL) && (*(block->mat->m + i) != NULL)) {
        (*(block->mat->m + i) + j)->occupied = *(*(block->block_map + i) + j);
      }
    }
  }
  return true;
}
