#include "frontend.h"

void render(game_info_t *game, tetris_states state) {
  WINDOW *gameWindow = newwin(HEIGHT + 2, 3 * WIDTH + 2, 0, 0);
  tetrino_t tetrino = game->current_figure;
  refresh();
  box(gameWindow, 0, 0);

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (game->map.matrix[i][j]) {
        mvwprintw(gameWindow, i + 1, 3 * j + 1, "[ ]");
      } else {
        mvwprintw(gameWindow, i + 1, 3 * j + 1, "   ");
      }
    }
  }

  for (int i = 0; i < tetrino.rows; i++) {
    for (int j = 0; j < tetrino.columns; j++) {
      if (tetrino.matrix[i][j]) {
        mvwprintw(gameWindow, tetrino.y_offset + i + 1,
                  3 * (tetrino.x_offset + j) + 1, "[ ]");
      } else {
        mvwprintw(gameWindow, tetrino.y_offset + i + 1,
                  3 * (tetrino.x_offset + j) + 1, "   ");
      }
    }
  }

  wrefresh(gameWindow);

  if (state == PAUSE || state == START) {
    WINDOW *textWindow = newwin(3, 7, 9, 13);
    refresh();
    box(gameWindow, 0, 0);
    if (state == START) {
      mvwprintw(textWindow, 1, 1, "START");
    } else {
      mvwprintw(textWindow, 1, 1, "PAUSE");
    }
    wrefresh(textWindow);
    delwin(textWindow);
  }

  if (state == GAMEOVER) {
    WINDOW *gameoverWindow = newwin(10, 10, 10, 10);
    refresh();
    box(gameWindow, 0, 0);
    if (game->stats.won) {
      mvwprintw(gameoverWindow, 1, 1, "WINNER!");
    } else {
      mvwprintw(gameoverWindow, 1, 1, "GAME OVER");
    }
    wrefresh(gameoverWindow);
    delwin(gameoverWindow);
  }

  WINDOW *paramsWindow = newwin(HEIGHT + 2, 3 * WIDTH + 2, 0, 3 * WIDTH + 4);
  refresh();
  box(paramsWindow, 0, 0);

  char score[10];
  sprintf(score, "%d", game->stats.score);
  mvwprintw(paramsWindow, 2, 5, "SCORE: ");
  mvwprintw(paramsWindow, 2, 12, "%s", score);

  char champion[10];
  sprintf(champion, "%d", game->stats.max_score);
  mvwprintw(paramsWindow, 4, 5, "MAX SCORE: ");
  mvwprintw(paramsWindow, 4, 16, "%s", champion);

  char level[10];
  sprintf(level, "%d", game->stats.level);
  mvwprintw(paramsWindow, 6, 5, "LEVEL: ");
  mvwprintw(paramsWindow, 6, 12, "%s", level);

  mvwprintw(paramsWindow, 12, 5, "NEXT");
  tetrino_t next_tetrino = {0};
  create_n_fill_tetrino(game->next_figure, &next_tetrino);
  for (int i = 0; i < next_tetrino.rows; i++) {
    for (int j = 0; j < next_tetrino.columns; j++) {
      if (next_tetrino.matrix[i][j]) {
        mvwprintw(paramsWindow, 12 + 4 + i, 5 + 5 * j, "[ ]");
      }
    }
  }
  remove_tetrino(&next_tetrino);

  wrefresh(paramsWindow);

  delwin(gameWindow);
  delwin(paramsWindow);
}