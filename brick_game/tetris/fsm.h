#ifndef FSM_H
#define FSM_H

#include <ncurses.h>

#include "backend.h"
#include "defines.h"
#include "objects.h"

#ifndef TEST_FLAG
#include "../../gui/cli/frontend.h"
#endif

signals get_signal(int user_input);
void sigact(signals sig, tetris_states *state, game_info_t *game);

void on_start_state(signals sig, tetris_states *state);
void on_pause_state(signals sig, tetris_states *state);
void on_spawn_state(tetris_states *state, game_info_t *game);
void on_moving_state(signals sig, tetris_states *state, game_info_t *game);
void on_connect_state(tetris_states *state, game_info_t *game);
void on_gameover_state(game_info_t *game);

#endif