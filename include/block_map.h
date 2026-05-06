#ifndef __TETRIS_BLOCK_MAP_H
#define __TETRIS_BLOCK_MAP_H

#include "block.h"

const static struct tetris_block_map DEFAULT_TETRIS_MAP[] = {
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

#endif
