#include "tetris.h"

int main(void) {
  WIN_INIT(START_SPEED);
  setlocale(LC_ALL, "");
  game_loop();
  endwin();
  return 0;
}

void game_loop() {
  game_info_t game;
  game_init(&game);

  bool break_flag = TRUE;
  int signal = 0;
  tetris_states state = START;

  while (break_flag) {
    if (state == GAMEOVER) break_flag = FALSE;

    sigact(get_signal(signal), &state, &game);

    if (state == MOVING || state == START || state == PAUSE) signal = getch();
  }

  while (get_signal(signal) != ENTER_BTN) {
    signal = getch();
  }
}
