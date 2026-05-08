#include "fsm.h"

signals get_signal(int user_input) {
  signals rc = NOSIG;
  if (user_input == KEY_UP) rc = ROTATE;
  if (user_input == KEY_DOWN)
    rc = MOVE_DOWN;
  else if (user_input == KEY_LEFT)
    rc = MOVE_LEFT;
  else if (user_input == KEY_RIGHT)
    rc = MOVE_RIGHT;
  else if (user_input == ESCAPE)
    rc = ESCAPE_BTN;
  else if (user_input == ENTER_KEY)
    rc = ENTER_BTN;

  return rc;
}

void sigact(signals sig, tetris_states *state, game_info_t *game) {
  switch (*state) {
    case START:
      on_start_state(sig, state);
      break;
    case SPAWN:
      on_spawn_state(state, game);
      break;
    case MOVING:
      on_moving_state(sig, state, game);
      break;
    case PAUSE:
      on_pause_state(sig, state);
      break;
    case CONNECT:
      on_connect_state(state, game);
      break;
    case GAMEOVER:
      on_gameover_state(game);
      break;
    default:
      break;
  }
#ifndef TEST_FLAG
  render(game, *state);
#endif
}

void on_start_state(signals sig, tetris_states *state) {
  if (sig == ENTER_BTN) {
    *state = SPAWN;
  }
}

void on_pause_state(signals sig, tetris_states *state) {
  if (sig == ENTER_BTN) {
    *state = MOVING;
  }
}

void on_spawn_state(tetris_states *state, game_info_t *game) {
  set_current_figure(game);
  game->next_figure = rand() % 7;
  *state = MOVING;
}

void on_moving_state(signals sig, tetris_states *state, game_info_t *game) {
  switch (sig) {
    case ROTATE:
      rotate_figure(game);
      *state = MOVING;
      break;
    case NOSIG:
    case MOVE_DOWN:
      switch (check_collide(game, DOWN)) {
        case COLLIDE_FAILURE:
          movedown(game);
          *state = MOVING;
          break;
        case COLLIDE_SUCCESS:
          *state = MOVING;
          break;
        case COLLIDE_CONNECTED:
          *state = CONNECT;
          break;
        default:
          break;
      }
      break;
    case MOVE_RIGHT:
      switch (check_collide(game, RIGHT)) {
        case COLLIDE_FAILURE:
          moveright(game);
          *state = MOVING;
          break;
        case COLLIDE_SUCCESS:
          *state = MOVING;
          break;
        case COLLIDE_CONNECTED:
          *state = CONNECT;
          break;
        default:
          break;
      }
      break;
    case MOVE_LEFT:
      switch (check_collide(game, LEFT)) {
        case COLLIDE_FAILURE:
          moveleft(game);
          *state = MOVING;
          break;
        case COLLIDE_SUCCESS:
          *state = MOVING;
          break;
        case COLLIDE_CONNECTED:
          *state = CONNECT;
          break;
        default:
          break;
      }
      break;
    case ESCAPE_BTN:
      *state = PAUSE;
      break;
    default:
      break;
  }
}

void on_connect_state(tetris_states *state, game_info_t *game) {
  add_figure(game);
  update_stats(game);
  if ((game->stats.level > 10) || check_gameover(game)) {
    *state = GAMEOVER;
  } else {
    *state = SPAWN;
  }
}

void on_gameover_state(game_info_t *game) {
  save_max_score(game);
  remove_tetrino(&game->current_figure);
}
