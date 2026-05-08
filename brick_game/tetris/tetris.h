#ifndef TETRIS_H
#define TETRIS_H

#include <locale.h>
#include <ncurses.h>
#include <unistd.h>

#include "defines.h"
#include "fsm.h"
#include "objects.h"

void game_loop();

#endif