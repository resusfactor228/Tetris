#ifndef BACKEND_H
#define BACKEND_H

#include <math.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "defines.h"
#include "objects.h"

void game_init(game_info_t *game);
void update_stats(game_info_t *game);
int destroy_lines(game_info_t *game);
void add_figure(game_info_t *game);
int check_gameover(game_info_t *game);
void shift_map(game_info_t *game, int index);
void create_n_fill_tetrino(figures figure, tetrino_t *result);
void create_tetrino(int rows, int columns, tetrino_t *result);
void remove_tetrino(tetrino_t *A);
void fill_tetrino(figures figure, tetrino_t *result);
void set_current_figure(game_info_t *game);

collide_states check_collide(game_info_t *game, directions dir);
collide_states check_collide_map(game_info_t *game, directions dir);
rotate_states check_collide_rotate(game_info_t *game, tetrino_t figure);
rotate_states check_collide_map_rotate(game_info_t *game, tetrino_t figure);
void movedown(game_info_t *game);
void moveright(game_info_t *game);
void moveleft(game_info_t *game);
void rotate_figure(game_info_t *game);

void save_max_score(game_info_t *game);

#endif