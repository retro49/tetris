#include <tetris.h>
#include "retest/include/retest.h"

static void base_test_object();

RETEST_TESTING_INIT

RETEST_TESTING_START
RETEST_TESTING_ADD(base_test_object);
RETEST_TESTING_END

static void base_test_object() {
  tetris *t = tetris_new(20, 20);
  tetris_free(t);
}
