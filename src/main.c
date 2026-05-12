#include "client/gui.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARG_OPTION_LENGTH(STR) (sizeof(STR) - 1)
#define ARG_OPTION_MODE "mode"
#define ARG_OPTION_SUB_MODE_TUI "tui"
#define ARG_OPTION_SUB_MODE_GUI "gui"
#define ARG_OPTION_SUB_MODE_SERVER "server"
#define ARG_OPTION_SUB_MODE_TUI_CODE 1
#define ARG_OPTION_SUB_MODE_GUI_CODE 2
#define ARG_OPTION_SUB_MODE_SERVER_CODE 3

int main(int argc, char **argv) {
  /// gui and tui support
  const char *option = *(argv + 1);

  // default game mode is tui
  uint16_t game_mode = ARG_OPTION_SUB_MODE_TUI_CODE;

  if (argc == 3) {
    if (strncmp(ARG_OPTION_MODE, *(argv + 1),
                ARG_OPTION_LENGTH(ARG_OPTION_MODE)) == 0) {
      if (strncmp(ARG_OPTION_SUB_MODE_GUI, *(argv + 2),
                  ARG_OPTION_LENGTH(ARG_OPTION_SUB_MODE_GUI)) == 0) {
        game_mode = ARG_OPTION_SUB_MODE_GUI_CODE;
      } else if (strncmp(ARG_OPTION_SUB_MODE_TUI, *(argv + 2),
                         ARG_OPTION_LENGTH(ARG_OPTION_SUB_MODE_TUI)) == 0) {
        game_mode = ARG_OPTION_SUB_MODE_TUI_CODE;
      } else if (strncmp(ARG_OPTION_SUB_MODE_SERVER, *(argv + 2),
                         ARG_OPTION_LENGTH(ARG_OPTION_SUB_MODE_SERVER)) == 0) {
        game_mode = ARG_OPTION_SUB_MODE_SERVER_CODE;
      } else {
        printf("[-] unknown game mode provided, unable to start\n");
        return 1;
      }
    }
  }
  // init the random generator
  srand((unsigned int)time(NULL));

  if (game_mode == ARG_OPTION_SUB_MODE_TUI_CODE) {
    printf("[+] starting game in tui mode\n");
  } else if (game_mode == ARG_OPTION_SUB_MODE_GUI_CODE) {
    printf("[+] starting game in gui mode\n");
    return gui_start();
  } else if (game_mode == ARG_OPTION_SUB_MODE_SERVER_CODE) {
    printf("[+] starting game server\n");
  } else {
    printf("[-] Unknown option provided\n");
  }
}
