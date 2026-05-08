#include "backend.h"

/**
 Функция game_init инициализирует структуру game_info.
*/
void game_init(game_info_t *game) {
  game_stats_t stats = {
      .level = 0, .score = 0, .speed = 1, .won = 1, .max_score = 0};
  map_t map = {0};
  tetrino_t tetrino = {0};
  game->stats = stats;
  game->map = map;
  game->current_figure = tetrino;
  game->next_figure = rand() % 7;

  FILE *file;
  int champion;

  char dir[100];
  char cwd[50];

  getcwd(cwd, sizeof(cwd));

  sprintf(dir, "%s/max_score.txt", cwd);
  file = fopen(dir, "r");

  fscanf(file, "%d", &champion);
  fclose(file);

  game->stats.max_score = champion;
}

/**
 Функция create_tetrino создаёт фигуру тетрамино.
*/
void create_tetrino(int rows, int columns, tetrino_t *result) {
  result->matrix = calloc(rows, sizeof(int *));
  for (int i = 0; i < rows; i++) {
    result->matrix[i] = calloc(columns, sizeof(int));
  }
  result->rows = rows;
  result->columns = columns;
}

/**
 Функция remove_tetrino удаляет фигуру тетрамино.
*/
void remove_tetrino(tetrino_t *A) {
  if (A && A->matrix) {
    for (int i = 0; i < A->rows; i++) {
      free(A->matrix[i]);
      A->matrix[i] = NULL;
    }
    free(A->matrix);
    A->matrix = NULL;
    A->columns = 0;
    A->rows = 0;
  }
}

/**
 Функция fill_tetrino заполняет фигуру тетрамино.
*/
void fill_tetrino(figures figure, tetrino_t *result) {
  switch (figure) {
    case FIGURE_1:
      result->matrix[0][0] = 1;
      result->matrix[0][1] = 1;
      result->matrix[0][2] = 1;
      result->matrix[0][3] = 1;
      break;
    case FIGURE_2:
      result->matrix[0][0] = 1;
      result->matrix[0][1] = 0;
      result->matrix[0][2] = 0;
      result->matrix[1][0] = 1;
      result->matrix[1][1] = 1;
      result->matrix[1][2] = 1;
      break;
    case FIGURE_3:
      result->matrix[0][0] = 0;
      result->matrix[0][1] = 0;
      result->matrix[0][2] = 1;
      result->matrix[1][0] = 1;
      result->matrix[1][1] = 1;
      result->matrix[1][2] = 1;
      break;
    case FIGURE_4:
      result->matrix[0][0] = 1;
      result->matrix[0][1] = 1;
      result->matrix[1][0] = 1;
      result->matrix[1][1] = 1;
      break;
    case FIGURE_5:
      result->matrix[0][0] = 0;
      result->matrix[0][1] = 1;
      result->matrix[0][2] = 1;
      result->matrix[1][0] = 1;
      result->matrix[1][1] = 1;
      result->matrix[1][2] = 0;
      break;
    case FIGURE_6:
      result->matrix[0][0] = 0;
      result->matrix[0][1] = 1;
      result->matrix[0][2] = 0;
      result->matrix[1][0] = 1;
      result->matrix[1][1] = 1;
      result->matrix[1][2] = 1;
      break;
    case FIGURE_7:
      result->matrix[0][0] = 1;
      result->matrix[0][1] = 1;
      result->matrix[0][2] = 0;
      result->matrix[1][0] = 0;
      result->matrix[1][1] = 1;
      result->matrix[1][2] = 1;
      break;
    default:
      break;
  }
}

/**
 Функция set_current_figure устанавливает текущую фигуру тетрамино.
*/
void set_current_figure(game_info_t *game) {
  if (game->current_figure.matrix) {
    remove_tetrino(&game->current_figure);
  }
  create_n_fill_tetrino(game->next_figure, &game->current_figure);

  game->current_figure.x_offset = X_OFFSET;
  game->current_figure.y_offset = Y_OFFSET;
}

/**
 Функция check_collide проверяет коллизии фигуры.
*/
collide_states check_collide(game_info_t *game, directions dir) {
  collide_states flag = COLLIDE_FAILURE;
  tetrino_t figure = game->current_figure;
  switch (dir) {
    case DOWN:
      flag = ((figure.y_offset + figure.rows == HEIGHT) ||
              check_collide_map(game, DOWN))
                 ? COLLIDE_CONNECTED
                 : flag;
      if (flag == COLLIDE_CONNECTED) {
        flag = COLLIDE_CONNECTED;
      }
      break;
    case RIGHT:
      if ((figure.x_offset + figure.columns == WIDTH)) {
        flag = COLLIDE_SUCCESS;
      } else {
        flag = check_collide_map(game, RIGHT);
      }
      break;
    case LEFT:
      if ((figure.x_offset == 0)) {
        flag = COLLIDE_SUCCESS;
      } else {
        flag = check_collide_map(game, LEFT);
      }
      break;
    default:
      break;
  }
  return flag;
}

/**
 Функция check_collide_map проверяет коллизии фигуры с пазлом.
*/
collide_states check_collide_map(game_info_t *game, directions dir) {
  collide_states flag = COLLIDE_FAILURE;
  tetrino_t figure = game->current_figure;
  switch (dir) {
    case DOWN:
      for (int i = 0; i < figure.rows && !flag; i++) {
        for (int j = 0; j < figure.columns && !flag; j++) {
          if (figure.matrix[i][j] &&
              game->map.matrix[figure.y_offset + i + 1][figure.x_offset + j]) {
            flag = COLLIDE_CONNECTED;
          }
        }
      }
      break;
    case RIGHT:
      for (int i = 0; i < figure.rows && !flag; i++) {
        for (int j = 0; j < figure.columns && !flag; j++) {
          if (figure.matrix[i][j] &&
              game->map.matrix[figure.y_offset + i][figure.x_offset + j + 1]) {
            flag = COLLIDE_CONNECTED;
          }
        }
      }
      break;
    case LEFT:
      for (int i = 0; i < figure.rows && !flag; i++) {
        for (int j = 0; j < figure.columns && !flag; j++) {
          if (figure.matrix[i][j] &&
              game->map.matrix[figure.y_offset + i][figure.x_offset + j - 1]) {
            flag = COLLIDE_CONNECTED;
          }
        }
      }
      break;
    default:
      break;
  }
  return flag;
}

/**
 Функция check_collide_rotate проверяет коллизии повернутой фигуры.
*/
rotate_states check_collide_rotate(game_info_t *game, tetrino_t figure) {
  rotate_states flag = ROTATE_SUCCESS;

  if ((figure.y_offset + figure.rows > HEIGHT) ||
      (figure.x_offset + figure.columns > WIDTH) ||
      (check_collide_map_rotate(game, figure) == ROTATE_ERROR)) {
    flag = ROTATE_ERROR;
  }

  return flag;
}

/**
 Функция check_collide_map_rotate проверяет коллизии повернутой фигуры с пазлом.
*/
rotate_states check_collide_map_rotate(game_info_t *game, tetrino_t figure) {
  rotate_states flag = ROTATE_SUCCESS;
  for (int i = 0; i < figure.rows && flag; i++) {
    for (int j = 0; j < figure.columns && flag; j++) {
      if ((figure.matrix[i][j] == 1) &&
          (figure.matrix[i][j] ==
           game->map.matrix[figure.y_offset + i][figure.x_offset + j])) {
        flag = ROTATE_ERROR;
      }
    }
  }
  return flag;
}

/**
 Функция movedown опускает фигуру на 1 блок вниз.
*/
void movedown(game_info_t *game) { game->current_figure.y_offset += 1; }

/**
 Функция moveright двигает фигуру на 1 блок вправо.
*/
void moveright(game_info_t *game) { game->current_figure.x_offset += 1; }

/**
 Функция moveleft двигает фигуру на 1 блок влево.
*/
void moveleft(game_info_t *game) { game->current_figure.x_offset -= 1; }

/**
 Функция rotate_figure поворачивает фигуру на 90 градусов по часовой стрелке.
*/
void rotate_figure(game_info_t *game) {
  int new_rows = game->current_figure.columns;
  int new_columns = game->current_figure.rows;

  tetrino_t rotated_figure;
  rotated_figure.rows = new_rows;
  rotated_figure.columns = new_columns;
  rotated_figure.x_offset = game->current_figure.x_offset;
  rotated_figure.y_offset = game->current_figure.y_offset;

  create_tetrino(new_rows, new_columns, &rotated_figure);
  for (int i = 0; i < new_columns; i++) {
    for (int j = 0; j < new_rows; j++) {
      rotated_figure.matrix[j][new_columns - 1 - i] =
          game->current_figure.matrix[i][j];
    }
  }

  if (!check_collide_rotate(game, rotated_figure)) {
    remove_tetrino(&rotated_figure);
  } else {
    remove_tetrino(&game->current_figure);
    game->current_figure = rotated_figure;
  }
}

/**
 Функция add_figure добавляет фигуру в пазл.
*/
void add_figure(game_info_t *game) {
  map_t *map = &game->map;
  tetrino_t figure = game->current_figure;

  for (int i = 0; i < figure.rows; i++) {
    for (int j = 0; j < figure.columns; j++) {
      if (figure.matrix[i][j])
        map->matrix[i + figure.y_offset][j + figure.x_offset] = 1;
    }
  }
}

/**
 Без комментариев.
*/
int check_gameover(game_info_t *game) {
  int flag = false;
  map_t map = game->map;

  for (int j = 0; j < WIDTH; j++) {
    if (map.matrix[0][j]) {
      flag = true;
      game->stats.won = 0;
    }
  }
  return flag;
}

/**
 Без комментариев.
*/
void create_n_fill_tetrino(figures figure, tetrino_t *result) {
  switch (figure) {
    case FIGURE_1:
      create_tetrino(1, 4, result);
      break;
    case FIGURE_2:
    case FIGURE_3:
      create_tetrino(2, 3, result);
      break;
    case FIGURE_4:
      create_tetrino(2, 2, result);
      break;
    case FIGURE_5:
    case FIGURE_6:
    case FIGURE_7:
      create_tetrino(2, 3, result);
      break;
    default:
      break;
  }

  fill_tetrino(figure, result);
}

/**
 Уничтожает заполненные линии пазла.
*/
int destroy_lines(game_info_t *game) {
  map_t map = game->map;
  bool flag = true;
  int counter = 0;

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH && flag; j++) {
      if (map.matrix[i][j]) {
        if ((j == WIDTH - 1) && flag) {
          shift_map(game, i);
          counter++;
        }
      } else {
        flag = false;
      }
    }
    flag = true;
  }
  return counter;
}

/**
 Сдвигает пазл по индексу index на 1 вниз.
*/
void shift_map(game_info_t *game, int index) {
  for (int i = index; i >= 1; i--) {
    for (int j = 0; j < WIDTH; j++) {
      game->map.matrix[i][j] = game->map.matrix[i - 1][j];
    }
  }
}

/**
 Без комментариев.
*/
void update_stats(game_info_t *game) {
  switch (destroy_lines(game)) {
    case 1:
      game->stats.score += 100;
      break;
    case 2:
      game->stats.score += 300;
      break;
    case 3:
      game->stats.score += 700;
      break;
    case 4:
      game->stats.score += 1500;
      break;
    case 5:
      game->stats.score += 3100;
      break;
    default:
      break;
  }
  game->stats.level = game->stats.score / NEW_LEVEL_THRESHOLD;
  game->stats.speed = START_SPEED / powf(1.75, game->stats.level);
}

/**
 Без комментариев.
*/
void save_max_score(game_info_t *game) {
  FILE *file;
  int champion;

  char dir[100];
  char cwd[50];
  getcwd(cwd, sizeof(cwd));
  sprintf(dir, "%s/max_score.txt", cwd);
  file = fopen(dir, "r");
  fscanf(file, "%d", &champion);
  fclose(file);

  if (game->stats.score > champion) {
    file = fopen(dir, "w");
    fprintf(file, "%d", game->stats.score);
    fclose(file);
  }
}
