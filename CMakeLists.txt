cmake_minimum_required(VERSION 4.1.0)
enable_testing()

project(tetris)

set(TETRIS_SOURCE_DIR src)
set(TETRIS_INCLUDE_DIR include)
set(TETRIS_TEST_DIR test)

set(RETRO_TETRIS_LIB_FILES
  ${TETRIS_SOURCE_DIR}/block.c       ${TETRIS_INCLUDE_DIR}/block.h
  ${TETRIS_SOURCE_DIR}/util.c       ${TETRIS_INCLUDE_DIR}/util.h
  ${TETRIS_SOURCE_DIR}/matrix2d.c   ${TETRIS_INCLUDE_DIR}/matrix2d.h
  ${TETRIS_SOURCE_DIR}/tetris.c     ${TETRIS_INCLUDE_DIR}/tetris.h
)

set(RETRO_TETRIS_GUI_FILES
  ${TETRIS_SOURCE_DIR}/client/gui.c ${TETRIS_INCLUDE_DIR}/client/gui.h
)

set(RETRO_TETRIS_SERVER_FILES
  ${TETRIS_SOURCE_DIR}/server/server.c ${TETRIS_INCLUDE_DIR}/server/server.h
)

add_library(retro_tetris ${RETRO_TETRIS_LIB_FILES})
target_include_directories(retro_tetris PUBLIC include)

add_executable(tetris_gui ${RETRO_TETRIS_GUI_FILES})
target_include_directories(tetris_gui PUBLIC include)
target_link_libraries(tetris_gui PUBLIC retro_tetris)
target_link_libraries(tetris_gui PUBLIC raylib)

set(RETRO_TETRIS_TEST_SOURSE_FILE 
  ${TETRIS_TEST_DIR}/tetris.c
)

add_executable(tetris_test ${RETRO_TETRIS_TEST_SOURSE_FILE})
target_include_directories(tetris_test PUBLIC include)
target_link_libraries(tetris_test PUBLIC retro_tetris)
add_test(NAME tetris_test COMMAND tetris_test)

add_executable(tetris_server ${RETRO_TETRIS_SERVER_FILES})
target_include_directories(tetris_server PUBLIC include)
target_link_libraries(tetris_server PUBLIC retro_tetris)

# not implemented yet
# add_executable(tetris_tui ${})
# add_executable(tetris_server ${})
