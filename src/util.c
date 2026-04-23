#include <stdlib.h>

int random_value(int min, int max) {
  if (max < min)
    return -1;

  int value = rand();
  return (value % (max - min)) + min;
}
