#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/// TODO: game implementation
/// So far I have been walking along the road of uncertainity.
/// I have no idea what I have been coding but I must finish
/// what is being started this time, otherwise what am I ?
/// Why do I exist?
/// Anyways, lets check what we have at this point and we will
/// be implementing what is left.
///
/// - A simple and effective element system for matrix operation
/// - Grid structure for the entire tetris game
///   - Grid is a container for multidimension of elements which by the way
///   is just a wrapper for a matrix with some additional properties

/// Checks if a provided pointer is NULL or not
/// If the given pointer is NULL then is returns the expression from the scope
#define CHECK_NULL(PTR, EXPRESSION)                                            \
  if (PTR == NULL)                                                             \
    EXPRESSION;

#define CHECK_NULL_BLOCK(b, EXPRESSION)                                        \
  if (b == NULL)                                                               \
    EXPRESSION;

#define CHECK_NULL_BLOCK_MATRIX(b, EXPRESSION)                                 \
  if (b->m2d == NULL)                                                          \
    EXPRESSION;

#define CHECK_NULL_BLOCK_FULL(b, EXPRESSION)                                   \
  if (b == NULL)                                                               \
    EXPRESSION;                                                                \
  if (b->m2d == NULL)                                                          \
    EXPRESSION;

/// Checks both a given tetris and block
#define CHECK_NULL_TETRIS_BLOCK(t, b, EXPRESSION)                              \
  if (t == NULL || b == NULL)                                                  \
    EXPRESSION;

#define CHECK_NULL_TETRIS(t, EXPRESSION)                                       \
  if (t == NULL)                                                               \
    EXPRESSION;

#define CHECK_NULL_TETRIS_GRID(t, EXPRESSION)                                  \
  if (t->g == NULL)                                                            \
    EXPRESSION;

#define CHECK_NULL_TETRIS_MATRIX(t, EXPRESSION)                                \
  if (t->g->m2d == NULL)                                                       \
    EXPRESSION;

#define CHECK_NULL_TETRIS_FULL(t, EXPRESSION)                                  \
  if (t == NULL)                                                               \
    EXPRESSION;                                                                \
  if (t->g == NULL)                                                            \
    EXPRESSION;                                                                \
  if (t->g->m2d == NULL)                                                       \
    EXPRESSION;

typedef enum game_state {
  GS_START,
  GS_PLAY,
  GS_PAUSE,
  GS_RESUME,
  GS_STOP
} game_state;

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

/// Grid the representation of the main game element
/// where players are going to have and blocks to be
/// controlled
typedef struct grid {
  element **m2d;

  int16_t row;
  int16_t col;
} grid;

/// create a new grid system with the provided
/// number of rows and columns
grid *grid_new(int16_t row, int16_t col);
/// clean up the given grid and free used memory
void grid_free(grid *);

grid *grid_new(int16_t row, int16_t col) {
  grid *g = NULL;
  g = malloc(sizeof(grid));
  CHECK_NULL(g, return NULL);

  g->row = row;
  g->col = col;

  g->m2d = malloc(sizeof(element *) * g->row);
  // XXX: this is a tricky macro, if the braces are gone then the game will
  // break.
  CHECK_NULL(g->m2d, {
    free(g);
    return NULL;
  });

  for (int16_t i = 0; i < g->row; i++) {
    *(g->m2d + i) = malloc(sizeof(element) * g->col);

    // check for failure in allocation of columns
    if (*(g->m2d + i) == NULL) {
      for (int16_t j = 0; j < g->row; j++) {
        if (*(g->m2d + j) != NULL) {
          free(*(g->m2d + j));
        }
      }

      free(g->m2d);
      free(g);
      return NULL;
    }

    element *row = *(g->m2d + i);
    for (int16_t j = 0; j < g->col; j++) {
      (row + i)->row = i;
      (row + j)->col = j;
      (row + j)->occupied = false;
    }
  }

  return g;
}

void grid_free(grid *g) {
  CHECK_NULL(g, return;);

  if (g->m2d != NULL) {
    for (int16_t i = 0; i < g->row; i++) {
      if (*(g->m2d + i) != NULL)
        free(*(g->m2d + i));
    }
    free(g->m2d);
  }

  free(g);
}

typedef struct block {
  int16_t row;
  int16_t col;
  element **m2d;
} block;

block *block_new(int16_t row, int16_t col, bool **map);
void block_free(block *b);

block *block_new(int16_t row, int16_t col, bool **map) {
  block *b = NULL;
  element **m2d;

  b = malloc(sizeof(block));
  if (b == NULL)
    return NULL;
  b->row = row;
  b->col = col;

  m2d = malloc(sizeof(element *));
  if (m2d == NULL) {
    free(b);
    return NULL;
  }

  for (int16_t i = 0; i < b->row; i++) {
    *(m2d + i) = malloc(sizeof(element) * b->col);
    if (*(m2d + i) == NULL) {
      for (int16_t j = 0; j < b->row; j++) {
        if (*(m2d + j) != NULL)
          free(*(m2d + j));
      }
      return NULL;
    }
  }

  return b;
}

void block_free(block *b) {
  if (b == NULL)
    return;

  if (b->m2d != NULL) {
    for (int16_t i = 0; i < b->row; i++) {
      if (*(b->m2d + i) != NULL) {
        free(*(b->m2d + i));
      }
    }
    free(b->m2d);
  }
  free(b);
}

typedef enum tetris_state {
  TS_ERROR = -1,
  TS_EMPTY = 0,
  TS_FULL,
  TS_ADDED,
  TS_INSUFFICIENT,
} tetris_state;

typedef struct tetris {
  grid *g;
  // current block
  block *b;
  int16_t bx;
  int16_t by;
} tetris;

#define TETRIS_DEFAULT_ROW 20
#define TETRIS_DEFAULT_COL 10

tetris *tetris_new();
void tetris_free(tetris *);
bool tetris_is_full(tetris *, block *);
/// Inject (copies) the structure of the block matrix
/// into the tetris grid matrix
bool tetris_inject_block(tetris *, block *);
tetris_state tetris_add_block(tetris *, block *);
/// returns true if sliding a block from the current position
/// is possible downwards
bool tetris_slide_block_possible(tetris *);

tetris *tetris_new() {
  tetris *t = NULL;
  t = malloc(sizeof(tetris));
  if (t == NULL)
    return NULL;

  t->g = grid_new(TETRIS_DEFAULT_ROW, TETRIS_DEFAULT_COL);
  if (t->g == NULL) {
    free(t);
    return NULL;
  }

  // set the block and injection position to null
  t->b = NULL;
  t->bx = 0;
  t->by = 0;

  return t;
}

void tetris_free(tetris *t) {
  if (t == NULL)
    return;

  if (t->g != NULL)
    grid_free(t->g);

  if (t->b != NULL)
    block_free(t->b);

  free(t);
}

bool tetris_is_full(tetris *t, block *b) {
  CHECK_NULL_TETRIS_FULL(t, return false);
  CHECK_NULL_BLOCK_FULL(b, return false);

  element **bm = b->m2d;    // block matrix
  element **gm = t->g->m2d; // grid matrix
  for (int16_t i = 0; i < b->row; i++) {
    for (int16_t j = 0; j < b->col; j++) {
      element *row_bm = *(bm + i);
      // now for a single element check against the rows and columns
      element elem = *(row_bm + j);
      int16_t er = elem.row;
      int16_t ec = elem.col;
      if (elem.occupied) {
        element grid_elem = *(*(t->g->m2d + er) + ec);
        if (grid_elem.occupied)
          return true;
      }
    }
  }
  return false;
}

bool tetris_inject_block(tetris *t, block *b) {
  CHECK_NULL_TETRIS_FULL(t, return false);
  CHECK_NULL_BLOCK_FULL(b, return false);

  element **gm = t->g->m2d;
  for (int16_t i = 0; i < b->row; i++) {
    element *brow = *(b->m2d + i);     // block row
    element *grow = *(gm + i + t->by); // grid row
    for (int16_t j = 0; j < b->col; j++) {
      element block_elem = *(brow + j);
      if (block_elem.occupied) {
        (grow + j + t->bx)->occupied = true;
      } else {
        (grow + j + t->bx)->occupied = false;
      }
      // TODO: injection is not done
    }
  }
  return true;
}

bool tetris_slide_block_possible(tetris *t) {
  CHECK_NULL_TETRIS_FULL(t, return false);
  CHECK_NULL_BLOCK_FULL(t->b, return false);

  grid *g = t->g;
  element **gm = g->m2d;    // lets grab the grid matrix
  element **bm = t->b->m2d; // block matrix

  // now we are at the bottom of the grid
  if (t->b->row + 1 > t->g->row)
    return false;
  // find the max row with occupied block element
  int16_t occupied_max_row = 0;
  for (int16_t i = 0; i < t->b->row; i++) {
    element *rbm = *(bm + i); // block row
    for (int16_t j = 0; j < t->b->col; j++) {
      // iterate over the columns and if
      // there is any occupied col then this row is the maximum
      if ((rbm + j)->occupied) {
        occupied_max_row = i;
      }
    }
  }
  // now we have the last column of a block with occupied element
  // it is possible to add one more to that row in the grid and check
  // if there is any occupied pieces

  // element *row_grid_last = *(gm + t->b->row + 1);

  return false;
}

tetris_state tetris_add_block(tetris *t, block *b) {
  if (t == NULL || b == NULL)
    return TS_ERROR;
  if (t->g == NULL)
    return TS_ERROR;
  if (t->g->m2d == NULL || b->m2d == NULL)
    return TS_ERROR;

  if (t->g->col < b->col || t->g->row < b->row)
    return TS_INSUFFICIENT;

  if (tetris_is_full(t, b))
    return TS_FULL;

  t->b = b;

  // TODO: this is trash, really
  // // iterate over the block matrix and copy
  // // the content into the grid matrix
  // for (int16_t i = 0; i < b->row; i++) {
  //   for (int16_t j = 0; j < b->col; j++) {
  //     int16_t grid_center_x = (t->g->col - b->col) / 2;
  //     element **bm = b->m2d;    // block matrix
  //     element **gm = t->g->m2d; // grid matrix

  //     element *rgm = *(gm + i); // each row of the grid matrix
  //     // now iterate over each column of the grid matrix and check
  //     // if there is any occupied element
  //     for (int16_t ri = 0; ri < t->g->col; ri++) {
  //       element elem = *(rgm + ri);
  //       if (elem.occupied)
  //         return TS_FULL;
  //     }
  //   }
  // }

  return TS_ADDED;
}

typedef struct game_context {
  game_state gs;
} game_context;

int random_value(int min, int max) {
  int value = 0;
  srand(time(NULL));
  for (int i = 0; i < 1 << 10; i++)
    value = min + rand() / ((RAND_MAX + 1u) / max);
  return value;
}

int main(int argc, char **argv) {
  for (int i = 0; i < 10; i++) {
    printf("%d\n", random_value(0, 10));
  }
}
