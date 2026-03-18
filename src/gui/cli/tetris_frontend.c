#if 0  // Deprecated legacy CLI frontend. Use BrickGameCLI.cpp instead.

#include "../../../inc/tetris_frontend.h"

#include <ncurses.h>

static WINDOW *field_win = NULL;
static WINDOW *stats_win = NULL;
static WINDOW *figure_win = NULL;
static WINDOW *debug_win = NULL;

/*

DEBUG

*/

#define DEBUG

void print_debug_figure(const GameInfo_t *game_info, WINDOW *win) {
  for (int i = 0; i < game_info->block.size; i++) {
    for (int j = 0; j < game_info->block.size; j++) {
      if (game_info->block.shape[i][j]) {
        int y = game_info->y + i;
        int x = game_info->x + j;
        if (y >= 0 && y < FIELD_HEIGHT && x >= 0 && x < FIELD_WIDTH)
          mvwprintw(win, y + 1, x * 2 + 1, "[]");
      }
    }
  }
}

void print_debug_field(const GameInfo_t *game_info) {
  werase(debug_win);
  box(debug_win, '*', '*');

  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (game_info->field[i][j])
        mvwprintw(debug_win, i + 1, j * 2 + 1, "[]");
      else if ((game_info->y - 1) == i && game_info->x == j)
        print_debug_figure(game_info, debug_win);
    }
  }

  wrefresh(debug_win);
}

/*

DEBUG

*/

// init
void init_windows() {
  initscr();
  curs_set(0);
  noecho();
  cbreak();
  keypad(stdscr, TRUE);
  nodelay(stdscr, TRUE);

  // делаем разноцветные фигуры, сохраняя цвет терминала
  start_color();
  use_default_colors();

  if (has_colors()) {
    // +1 т.к. стандартный вывод уже занял 0
    // красный
    init_pair(FIRST_BLOCK + 1, COLOR_RED, -1);
    // оранжевый — используем комбинацию желтого и красного
    init_pair(SECOND_BLOCK + 1, COLOR_YELLOW, COLOR_RED);
    // желтый
    init_pair(THIRD_BLOCK + 1, COLOR_YELLOW, -1);
    // розовый
    init_pair(FOURTH_BLOCK + 1, COLOR_MAGENTA, -1);
    // синий
    init_pair(FIFTH_BLOCK + 1, COLOR_BLUE, -1);
    // фиолетовый
    init_pair(SIXTH_BLOCK + 1, COLOR_MAGENTA, -1);
    // зеленый
    init_pair(SEVENTH_BLOCK + 1, COLOR_GREEN, -1);
  }

  // Создаем постоянные окна
  field_win = newwin(FIELD_HEIGHT + 2, 4 * FIELD_WIDTH + 2, 1, 1);
  figure_win = newwin(FIELD_WIDTH, FIELD_HEIGHT + 3, 1, 4 * FIELD_WIDTH + 5);
  stats_win = newwin(FIELD_WIDTH, FIELD_HEIGHT + 3, FIELD_WIDTH + 3,
                     4 * FIELD_WIDTH + 5);

#ifdef DEBUG
  debug_win = newwin(FIELD_HEIGHT + 2, 2 * FIELD_WIDTH + 2, 1, 7 * FIELD_WIDTH);
#endif

  box(field_win, '*', '*');
  box(stats_win, '|', '-');
  box(figure_win, '|', '-');
  box(debug_win, '#', '#');
}

// render
void render(State_t *state) {
  const GameInfo_t *game_info = &state->game_info;

  if (state->status == ERROR) {
    print_error_message(game_info);
  } else if (state->status == INITIAL) {
    print_initial_message();
  } else if (state->status == MOVING || state->status == SPAWN) {
    print_field(game_info, state->pause);
    print_stats(game_info);
    print_debug_field(game_info);
    print_figure_field(game_info);
  } else if (state->status == GAMEOVER) {
    print_gameover_banner(game_info);
  }
}

// print fields
void print_figure(const GameInfo_t *game_info, WINDOW *win) {
  wattron(win, COLOR_PAIR(game_info->block.type + 1));

  for (int i = 0; i < game_info->block.size; i++) {
    for (int j = 0; j < game_info->block.size; j++) {
      if (game_info->block.shape[i][j]) {
        int y = game_info->y + i;
        int x = game_info->x + j;
        if (y >= 0 && y < FIELD_HEIGHT && x >= 0 && x < FIELD_WIDTH) {
          mvwprintw(win, y + 1, x * 4 + 1, "[][]");
        }
      }
    }
  }

  wattroff(win, COLOR_PAIR(game_info->block.type + 1));
}

void draw_pause() {
  int pause_control_width = FIELD_WIDTH / 5;
  int pause_contol_height = FIELD_HEIGHT / 3;
  // рисуем паузу в случае если пауза
  for (int i = pause_contol_height; i < FIELD_HEIGHT - pause_contol_height;
       i++) {
    for (int j = pause_control_width; j < FIELD_WIDTH - pause_control_width;
         j++) {
      if (!(j >= 2 * pause_control_width && j < 3 * pause_control_width))
        mvwprintw(field_win, i + 1, j * 4 + 1, "####");
    }
  }
}

void print_field(const GameInfo_t *game_info, int pause) {
  werase(stdscr);
  wrefresh(stdscr);

  werase(field_win);
  box(field_win, '*', '*');

  for (int i = 0; i < FIELD_WIDTH; i++) {
    mvwprintw(field_win, 1 + 1, i * 4 + 1, "----");
  }

  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (game_info->field[i][j])
        mvwprintw(field_win, i + 1, j * 4 + 1, "[][]");
      else if ((game_info->y - 1) == i && game_info->x == j)
        print_figure(game_info, field_win);
    }
  }

  if (pause) draw_pause();

  wrefresh(field_win);
}

void print_stats(const GameInfo_t *game_info) {
  werase(stats_win);
  box(stats_win, '|', '-');

  mvwprintw(stats_win, 2, 6, "LEVEL: %d", game_info->level);
  mvwprintw(stats_win, 4, 6, "SCORE: %d", game_info->score);
  mvwprintw(stats_win, 6, 5, "MAX_SCORE: %d", game_info->max_score);

  wrefresh(stats_win);
}

void print_figure_for_figure_field(const GameInfo_t *game_info) {
  int win_height, win_width;
  getmaxyx(figure_win, win_height, win_width);

  char message[] = "NEXT FIGURE:";
  size_t str_len = strlen(message);

  mvwprintw(figure_win, 1, win_width / 2 - str_len / 2, "%s", message);

  int block_w = 4;
  int block_h = 1;

  int start_y = (win_height - game_info->next_block.size * block_h) / 2;
  int start_x = (win_width - game_info->next_block.size * block_w) / 2;

  for (int i = 0; i < game_info->next_block.size; i++) {
    for (int j = 0; j < game_info->next_block.size; j++) {
      if (game_info->next_block.shape[i][j]) {
        int y = start_y + i * block_h;
        int x = start_x + j * block_w;
        mvwprintw(figure_win, y, x, "[][]");
      }
    }
  }
}

void print_figure_field(const GameInfo_t *game_info) {
  werase(figure_win);
  box(figure_win, '|', '-');
  print_figure_for_figure_field(game_info);

  wrefresh(figure_win);
}

void print_error_message() {
  werase(stdscr);
  int rows, cols;
  getmaxyx(stdscr, rows, cols);
  char message[] = "ERROR OCCURRED, PROGRAM TERMINATED!";
  size_t str_len = strlen(message);
  mvwprintw(stdscr, (rows / 2) + 2, (cols / 2 - (int)str_len / 2), "%s",
            message);
  wrefresh(stdscr);
}

void print_terminate_banner() {
  werase(stdscr);
  int rows, cols;
  getmaxyx(stdscr, rows, cols);
  char message[] = "Have a nice day, ${username}!";
  size_t str_len = strlen(message);
  mvwprintw(stdscr, rows / 2, cols / 2 - (int)str_len / 2, "%s", message);
  wrefresh(stdscr);
}

void print_initial_message() {
  werase(stdscr);
  int rows, cols;
  getmaxyx(stdscr, rows, cols);
  mvprintw(rows / 2 - 4, cols / 2 - 20, "PRESS \"S\" TO START");
  mvprintw(rows / 2, cols / 2 - 20, "PRESS \"ESC\" TO EXIT");
  wrefresh(stdscr);
}

void print_gameover_banner(const GameInfo_t *game_info) {
  werase(field_win);
  int rows, cols;
  getmaxyx(field_win, rows, cols);
  mvwprintw(field_win, rows / 2 - 2, cols - 30, "GAMEOVER! SCORE: %d",
            game_info->score);
  if (game_info->score / 600 >= 10)
    mvwprintw(field_win, rows / 2 - 4, cols - 30, "YOU WIN!!");
  mvwprintw(field_win, rows / 2, cols - 30, "PRESS \"S\" TO START");
  mvwprintw(field_win, rows / 2 + 2, cols - 30, "PRESS \"ESC\" TO EXIT");
  wrefresh(field_win);
}

// destroy game
void cleanup_windows() {
  if (field_win) delwin(field_win);
  if (stats_win) delwin(stats_win);
  if (debug_win) delwin(debug_win);
  if (figure_win) delwin(figure_win);
  endwin();
}

#endif  // deprecated legacy CLI frontend
