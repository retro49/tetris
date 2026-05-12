#include "client/tui.h"

int tui_start() {
  tui_end();
  return 0;
}

int tui_end() { return 0; }

int main(int argc, char **argv) { return tui_start(); }
