#ifndef OBJECTS_H
#define OBJECTS_H

#include "defines.h"

typedef struct map {
  int matrix[HEIGHT][WIDTH];
} map_t;

typedef struct game_stats {
  int score;
  int max_score;
  int level;
  int speed;
  int won;
} game_stats_t;

typedef struct tetrino {
  int x_offset;
  int y_offset;
  int rows;
  int columns;
  int** matrix;
} tetrino_t;

typedef enum {
  FIGURE_1,
  FIGURE_2,
  FIGURE_3,
  FIGURE_4,
  FIGURE_5,
  FIGURE_6,
  FIGURE_7
} figures;

typedef enum { UP, DOWN, RIGHT, LEFT } directions;

typedef enum { ROTATE_ERROR, ROTATE_SUCCESS } rotate_states;

typedef enum {
  COLLIDE_FAILURE,
  COLLIDE_SUCCESS,
  COLLIDE_CONNECTED
} collide_states;

typedef enum {
  START,
  PAUSE,
  SPAWN,
  MOVING,
  CONNECT,
  GAMEOVER,
} tetris_states;

typedef enum {
  ROTATE,
  MOVE_DOWN,
  MOVE_RIGHT,
  MOVE_LEFT,
  ESCAPE_BTN,
  ENTER_BTN,
  NOSIG
} signals;

typedef struct game_info {
  map_t map;
  game_stats_t stats;
  tetrino_t current_figure;
  figures next_figure;
} game_info_t;

#endif