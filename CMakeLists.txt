cmake_minimum_required(VERSION 4.1.0)

project(tetris)

set(TETRIS_SOURCE_DIR src)
set(TETRIS_INCLUDE_DIR include)

set(TETRIS_SOURCE_FILES 
  ${TETRIS_SOURCE_DIR}/block.c       ${TETRIS_INCLUDE_DIR}/block.h
  ${TETRIS_SOURCE_DIR}/util.c       ${TETRIS_INCLUDE_DIR}/util.h
  ${TETRIS_SOURCE_DIR}/tetris.c     ${TETRIS_INCLUDE_DIR}/tetris.h
  ${TETRIS_SOURCE_DIR}/matrix2d.c   ${TETRIS_INCLUDE_DIR}/matrix2d.h
  ${TETRIS_SOURCE_DIR}/main.c
)

add_executable(tetris ${TETRIS_SOURCE_FILES})
target_link_libraries(tetris PUBLIC raylib)
target_include_directories(tetris PUBLIC include)
