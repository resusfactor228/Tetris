#include <check.h>

#include "../brick_game/tetris/fsm.h"

// Tests for backend
START_TEST(backend) {
  tetris_states state = START;
  game_info_t game;
  game_init(&game);
  game.next_figure = FIGURE_4;

  tetrino_t tetrino;
  create_n_fill_tetrino(FIGURE_1, &tetrino);
  remove_tetrino(&tetrino);
  create_n_fill_tetrino(FIGURE_2, &tetrino);
  remove_tetrino(&tetrino);
  create_n_fill_tetrino(FIGURE_5, &tetrino);
  remove_tetrino(&tetrino);
  create_n_fill_tetrino(FIGURE_6, &tetrino);
  remove_tetrino(&tetrino);
  create_n_fill_tetrino(FIGURE_7, &tetrino);
  remove_tetrino(&tetrino);

  sigact(get_signal(ENTER_KEY), &state, &game);

  ck_assert_int_eq(state, SPAWN);

  for (int i = 0; i < 11; i++) {
    sigact(get_signal(KEY_RIGHT), &state, &game);
  }

  sigact(get_signal(KEY_UP), &state, &game);

  ck_assert_int_eq(state, MOVING);

  for (int i = 0; i < 11; i++) {
    sigact(get_signal(KEY_LEFT), &state, &game);
  }

  sigact(get_signal(KEY_UP), &state, &game);

  for (int i = 0; i < 20; i++) {
    sigact(get_signal(KEY_DOWN), &state, &game);
  }
  sigact(get_signal(KEY_DOWN), &state, &game);

  ck_assert_int_eq(state, CONNECT);

  game.next_figure = FIGURE_4;
  sigact(get_signal(KEY_DOWN), &state, &game);

  ck_assert_int_eq(state, SPAWN);

  sigact(get_signal(KEY_LEFT), &state, &game);
  sigact(get_signal(KEY_LEFT), &state, &game);
  sigact(get_signal(KEY_LEFT), &state, &game);

  for (int i = 0; i < 20; i++) {
    sigact(get_signal(KEY_DOWN), &state, &game);
  }
  sigact(get_signal(KEY_DOWN), &state, &game);
  game.next_figure = FIGURE_4;
  sigact(get_signal(KEY_DOWN), &state, &game);

  sigact(get_signal(KEY_UP), &state, &game);

  for (int i = 0; i < 20; i++) {
    sigact(get_signal(KEY_DOWN), &state, &game);
  }
  sigact(get_signal(KEY_DOWN), &state, &game);
  game.next_figure = FIGURE_4;
  sigact(get_signal(KEY_DOWN), &state, &game);

  sigact(get_signal(KEY_LEFT), &state, &game);
  sigact(get_signal(KEY_RIGHT), &state, &game);
  sigact(get_signal(KEY_RIGHT), &state, &game);

  for (int i = 0; i < 20; i++) {
    sigact(get_signal(KEY_DOWN), &state, &game);
  }
  sigact(get_signal(KEY_DOWN), &state, &game);
  game.next_figure = FIGURE_4;
  sigact(get_signal(KEY_DOWN), &state, &game);

  sigact(get_signal(KEY_LEFT), &state, &game);
  sigact(get_signal(KEY_RIGHT), &state, &game);
  sigact(get_signal(KEY_RIGHT), &state, &game);
  sigact(get_signal(KEY_RIGHT), &state, &game);
  sigact(get_signal(KEY_RIGHT), &state, &game);
  for (int i = 0; i < 20; i++) {
    sigact(get_signal(KEY_DOWN), &state, &game);
  }
  sigact(get_signal(KEY_DOWN), &state, &game);
  game.next_figure = FIGURE_3;
  sigact(get_signal(KEY_DOWN), &state, &game);
  sigact(get_signal(KEY_DOWN), &state, &game);

  for (int i = 0; i < 20; i++) {
    sigact(get_signal(KEY_DOWN), &state, &game);
  }
  sigact(get_signal(KEY_DOWN), &state, &game);
  game.next_figure = FIGURE_3;
  sigact(get_signal(KEY_DOWN), &state, &game);
  sigact(get_signal(KEY_DOWN), &state, &game);
  sigact(get_signal(ESCAPE), &state, &game);

  ck_assert_int_eq(state, PAUSE);

  sigact(get_signal(ENTER_KEY), &state, &game);
  sigact(get_signal(KEY_DOWN), &state, &game);

  for (int i = 0; i < 18; i += 2) {
    for (int j = 0; j < 18 - i; j++) {
      sigact(get_signal(KEY_DOWN), &state, &game);
    }
    sigact(get_signal(KEY_DOWN), &state, &game);
    game.next_figure = FIGURE_3;
    sigact(get_signal(KEY_DOWN), &state, &game);
    sigact(get_signal(KEY_DOWN), &state, &game);
  }
  sigact(get_signal(KEY_DOWN), &state, &game);
  ck_assert_int_eq(state, GAMEOVER);
  sigact(get_signal(KEY_DOWN), &state, &game);
}
END_TEST

int main() {
  TCase* tcase_core = tcase_create("Core");
  Suite* suite = suite_create("Tetris Tests");

  tcase_add_test(tcase_core, backend);

  suite_add_tcase(suite, tcase_core);
  SRunner* runner = srunner_create(suite);
  srunner_run_all(runner, CK_NORMAL);
  int failed_count = srunner_ntests_failed(runner);
  srunner_free(runner);

  return (failed_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}