#ifndef DEFINES_H
#define DEFINES_H

#define WIN_INIT(time)    \
  {                       \
    initscr();            \
    noecho();             \
    cbreak();             \
    curs_set(0);          \
    keypad(stdscr, TRUE); \
    timeout(time);        \
  }

#define WIDTH 10
#define HEIGHT 22

#define X_OFFSET 4
#define Y_OFFSET 0

#define MAX_LEVEL 10
#define NEW_LEVEL_THRESHOLD 600
#define START_SPEED 1000

#define ESCAPE 27
#define ENTER_KEY 10

#endif