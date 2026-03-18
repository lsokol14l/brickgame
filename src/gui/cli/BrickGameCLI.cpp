#include <ncurses.h>

#include <algorithm>
#include <chrono>
#include <string>
#include <thread>
#include <vector>

#include "../../brick_game/snake/SnakeModel.hpp"
#include "../../brick_game/tetris/TetrisModel.hpp"

using namespace std::chrono_literals;

using s21::Point;
using s21::SnakeModel;
using s21::TetrisModel;

namespace {

constexpr short kSnakeBodyColor = 1;
constexpr short kSnakeHeadColor = 2;
constexpr short kSnakeAppleColor = 3;
constexpr short kTetrisColorBase = 10;
constexpr short kTextHighlightColor = 20;

constexpr int kMinIntervalMs = 60;
constexpr int kTetrisBaseSpeed = 500;
constexpr int kTetrisSpeedStep = 50;

constexpr const char* kFilledCell = "[]";
constexpr const char* kSnakeHeadCell = "()";
constexpr const char* kAppleCell = "@@";

inline std::string SnakeStatusToString(Snake::Status status) {
  switch (status) {
    case Snake::INITIAL:
      return "INITIAL";
    case Snake::MOVING:
      return "MOVING";
    case Snake::GAMEOVER:
      return "GAMEOVER";
    case Snake::WIN:
      return "WIN";
    case Snake::GAME_PAUSE:
      return "PAUSED";
    case Snake::EXIT:
      return "EXIT";
  }
  return "UNKNOWN";
}

inline std::string TetrisStatusToString(Tetris::Status status) {
  switch (status) {
    case Tetris::INITIAL:
      return "INITIAL";
    case Tetris::SPAWN:
      return "SPAWN";
    case Tetris::MOVING:
      return "MOVING";
    case Tetris::SHIFTING:
      return "SHIFTING";
    case Tetris::ATTACHING:
      return "ATTACHING";
    case Tetris::GAMEOVER:
      return "GAMEOVER";
    case Tetris::GAME_PAUSE:
      return "PAUSED";
    case Tetris::WIN:
      return "WIN";
  }
  return "UNKNOWN";
}

class NcursesFrontend {
 public:
  NcursesFrontend()
      : fieldWin_(nullptr),
        infoWin_(nullptr),
        nextWin_(nullptr),
        initialized_(false) {}

  void init() {
    if (initialized_) return;

    initscr();
    curs_set(0);
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    initColors();

    const int fieldHeight = FIELD_HEIGHT + 2;
    const int fieldWidth = FIELD_WIDTH * 2 + 2;

    fieldWin_ = newwin(fieldHeight, fieldWidth, 1, 2);
    infoWin_ = newwin(fieldHeight, 30, 1, fieldWidth + 4);
    nextWin_ = newwin(10, 30, fieldHeight + 2, fieldWidth + 4);

    box(fieldWin_, 0, 0);
    box(infoWin_, 0, 0);
    box(nextWin_, 0, 0);

    wrefresh(fieldWin_);
    wrefresh(infoWin_);
    wrefresh(nextWin_);

    initialized_ = true;
  }

  void cleanup() {
    if (!initialized_) return;

    if (fieldWin_) {
      delwin(fieldWin_);
      fieldWin_ = nullptr;
    }
    if (infoWin_) {
      delwin(infoWin_);
      infoWin_ = nullptr;
    }
    if (nextWin_) {
      delwin(nextWin_);
      nextWin_ = nullptr;
    }

    endwin();
    initialized_ = false;
  }

  void resetGameScreen() {
    if (!initialized_) return;

    werase(fieldWin_);
    werase(infoWin_);
    werase(nextWin_);

    box(fieldWin_, 0, 0);
    box(infoWin_, 0, 0);
    box(nextWin_, 0, 0);

    wrefresh(fieldWin_);
    wrefresh(infoWin_);
    wrefresh(nextWin_);

    flushinp();
  }

  void drawSnake(const GameInfo_t& info, Snake::Status status) {
    drawSnakeField(info, status);
    drawSnakePanel(info, status);
    drawSnakeInstructions(status);
  }

  void drawTetris(const GameInfo_t& info, Tetris::Status status) {
    drawTetrisField(info, status);
    drawTetrisPanel(info, status);
    drawNextBlock(info);
  }

 private:
  void initColors() {
    start_color();
    use_default_colors();

    if (!has_colors()) return;

    init_pair(kSnakeBodyColor, COLOR_GREEN, -1);
    init_pair(kSnakeHeadColor, COLOR_YELLOW, -1);
    init_pair(kSnakeAppleColor, COLOR_RED, -1);
    init_pair(kTextHighlightColor, COLOR_CYAN, -1);

    init_pair(kTetrisColorBase + 0, COLOR_CYAN, -1);
    init_pair(kTetrisColorBase + 1, COLOR_BLUE, -1);
    init_pair(kTetrisColorBase + 2, COLOR_MAGENTA, -1);
    init_pair(kTetrisColorBase + 3, COLOR_YELLOW, -1);
    init_pair(kTetrisColorBase + 4, COLOR_RED, -1);
    init_pair(kTetrisColorBase + 5, COLOR_GREEN, -1);
    init_pair(kTetrisColorBase + 6, COLOR_WHITE, -1);
  }

  void drawSnakeField(const GameInfo_t& info, Snake::Status status) {
    werase(fieldWin_);
    box(fieldWin_, 0, 0);

    for (int y = 0; y < FIELD_HEIGHT; ++y) {
      for (int x = 0; x < FIELD_WIDTH; ++x) {
        int cell = info.field[y][x];
        if (cell == 0) continue;

        const char* glyph = kFilledCell;
        short color = kSnakeBodyColor;
        if (cell == SNAKE_HEAD) {
          color = kSnakeHeadColor;
          glyph = kSnakeHeadCell;
        } else if (cell == APPLE) {
          color = kSnakeAppleColor;
          glyph = kAppleCell;
        }

        wattron(fieldWin_, COLOR_PAIR(color));
        mvwprintw(fieldWin_, y + 1, x * 2 + 1, "%s", glyph);
        wattroff(fieldWin_, COLOR_PAIR(color));
      }
    }

    if (status == Snake::INITIAL) {
      drawOverlay(fieldWin_, {"Press S to start"});
    } else if (status == Snake::GAMEOVER) {
      drawOverlay(fieldWin_, {"Game Over", "Press S to restart"});
    } else if (status == Snake::WIN) {
      drawOverlay(fieldWin_, {"You win!", "Press S to restart"});
    } else if (status == Snake::GAME_PAUSE) {
      drawOverlay(fieldWin_, {"Paused"});
    }

    wrefresh(fieldWin_);
  }

  void drawSnakePanel(const GameInfo_t& info, Snake::Status status) {
    werase(infoWin_);
    box(infoWin_, 0, 0);

    mvwprintw(infoWin_, 1, 2, "SNAKE");
    mvwprintw(infoWin_, 3, 2, "Status: %s",
              SnakeStatusToString(status).c_str());
    mvwprintw(infoWin_, 5, 2, "Score: %d", info.score);
    mvwprintw(infoWin_, 6, 2, "High score: %d", info.high_score);
    mvwprintw(infoWin_, 7, 2, "Level: %d", info.level);
    mvwprintw(infoWin_, 8, 2, "Speed: %d",
              std::max(info.speed, kMinIntervalMs));

    wrefresh(infoWin_);
  }

  void drawSnakeInstructions(Snake::Status status) {
    werase(nextWin_);
    box(nextWin_, 0, 0);

    mvwprintw(nextWin_, 1, 2, "Controls:");
    mvwprintw(nextWin_, 2, 2, "Arrows - Move");
    mvwprintw(nextWin_, 3, 2, "Space  - Boost");
    mvwprintw(nextWin_, 4, 2, "S      - Start/Restart");
    mvwprintw(nextWin_, 5, 2, "P      - Pause");
    mvwprintw(nextWin_, 6, 2, "ESC    - Menu");

    if (status == Snake::GAME_PAUSE) {
      wattron(nextWin_, COLOR_PAIR(kTextHighlightColor));
      mvwprintw(nextWin_, 8, 2, "Paused");
      wattroff(nextWin_, COLOR_PAIR(kTextHighlightColor));
    }

    wrefresh(nextWin_);
  }

  void drawTetrisField(const GameInfo_t& info, Tetris::Status status) {
    werase(fieldWin_);
    box(fieldWin_, 0, 0);

    for (int y = 0; y < FIELD_HEIGHT; ++y) {
      for (int x = 0; x < FIELD_WIDTH; ++x) {
        int cell = info.field[y][x];
        if (cell == 0) continue;

        short colorIndex = kTetrisColorBase + ((cell - 1) % 7);
  wattron(fieldWin_, COLOR_PAIR(colorIndex));
  mvwprintw(fieldWin_, y + 1, x * 2 + 1, "%s", kFilledCell);
  wattroff(fieldWin_, COLOR_PAIR(colorIndex));
      }
    }

    if (status == Tetris::INITIAL) {
      drawOverlay(fieldWin_, {"Press S to start"});
    } else if (status == Tetris::GAMEOVER) {
      drawOverlay(fieldWin_, {"Game Over", "Press S to restart"});
    } else if (status == Tetris::GAME_PAUSE) {
      drawOverlay(fieldWin_, {"Paused"});
    } else if (status == Tetris::WIN) {
      drawOverlay(fieldWin_, {"You win!"});
    }

    wrefresh(fieldWin_);
  }

  void drawTetrisPanel(const GameInfo_t& info, Tetris::Status status) {
    werase(infoWin_);
    box(infoWin_, 0, 0);

    mvwprintw(infoWin_, 1, 2, "TETRIS");
    mvwprintw(infoWin_, 3, 2, "Status: %s",
              TetrisStatusToString(status).c_str());
    mvwprintw(infoWin_, 5, 2, "Score: %d", info.score);
    mvwprintw(infoWin_, 6, 2, "High score: %d", info.high_score);
    mvwprintw(infoWin_, 7, 2, "Level: %d", info.level);
    mvwprintw(infoWin_, 8, 2, "Speed: %d",
              std::max(info.speed, kMinIntervalMs));

    wrefresh(infoWin_);
  }

  void drawNextBlock(const GameInfo_t& info) {
    werase(nextWin_);
    box(nextWin_, 0, 0);

    mvwprintw(nextWin_, 1, 2, "Controls:");
    mvwprintw(nextWin_, 2, 2, "Arrows - Move");
    mvwprintw(nextWin_, 3, 2, "Space  - Rotate");
    mvwprintw(nextWin_, 4, 2, "S      - Start/Restart");
    mvwprintw(nextWin_, 5, 2, "P      - Pause");
    mvwprintw(nextWin_, 6, 2, "ESC    - Menu");

    const int previewLabelY = 8;
    const int previewStartY = previewLabelY + 2;
    mvwprintw(nextWin_, previewLabelY, 2, "Next:");

    for (int i = 0; i < MAX_BLOCK_SIZE; ++i) {
      for (int j = 0; j < MAX_BLOCK_SIZE; ++j) {
        int value = info.next[i][j];
        if (!value) continue;

        short colorIndex = kTetrisColorBase + ((value - 1) % 7);
        wattron(nextWin_, COLOR_PAIR(colorIndex));
        mvwprintw(nextWin_, previewStartY + i, 2 + j * 2, "%s", kFilledCell);
        wattroff(nextWin_, COLOR_PAIR(colorIndex));
      }
    }

    wrefresh(nextWin_);
  }

  void drawOverlay(WINDOW* win, const std::vector<std::string>& lines) {
    int height = getmaxy(win);
    int width = getmaxx(win);

    wattron(win, COLOR_PAIR(kTextHighlightColor));
    for (size_t idx = 0; idx < lines.size(); ++idx) {
      const std::string& line = lines[idx];
      int y = height / 2 - static_cast<int>(lines.size()) / 2 +
              static_cast<int>(idx);
      int x = (width - static_cast<int>(line.size())) / 2;
      mvwprintw(win, y, x, "%s", line.c_str());
    }
    wattroff(win, COLOR_PAIR(kTextHighlightColor));
  }

  WINDOW* fieldWin_;
  WINDOW* infoWin_;
  WINDOW* nextWin_;
  bool initialized_;
};

class SnakeCliGame {
 public:
  SnakeCliGame() : direction_{0, -1} {
    model_.setState(Snake::INITIAL);
    model_.setPause(false);
    nextStep_ = std::chrono::steady_clock::now() + currentInterval();
  }

  void handleAction(UserAction_t action) {
    auto state = model_.getState();
    switch (action) {
      case Start:
        if (state == Snake::INITIAL) {
          start();
        } else if (state == Snake::GAMEOVER || state == Snake::WIN) {
          restart();
        }
        break;
      case Pause:
        if (state == Snake::MOVING || state == Snake::GAME_PAUSE) togglePause();
        break;
      case Left:
        if (state == Snake::MOVING) setDirection({-1, 0});
        break;
      case Right:
        if (state == Snake::MOVING) setDirection({1, 0});
        break;
      case Up:
        if (state == Snake::MOVING) setDirection({0, -1});
        break;
      case Down:
        if (state == Snake::MOVING) setDirection({0, 1});
        break;
      case Action:
        if (state == Snake::MOVING) accelerate();
        break;
      case Terminate:
        model_.setState(Snake::EXIT);
        break;
    }
  }

  void update() {
    if (model_.getState() != Snake::MOVING) return;

    auto now = std::chrono::steady_clock::now();
    if (now >= nextStep_) {
      model_.moveSnake(direction_);
      if (model_.getState() == Snake::MOVING) {
        nextStep_ = now + currentInterval();
      }
    }
  }

  const GameInfo_t& info() const { return model_.getGameInfo(); }
  Snake::Status status() const { return model_.getState(); }

  void resumeTimer() {
    nextStep_ = std::chrono::steady_clock::now() + currentInterval();
  }

 private:
  void start() {
    direction_ = {0, -1};
    model_.setState(Snake::MOVING);
    model_.setPause(false);
    nextStep_ = std::chrono::steady_clock::now() + currentInterval();
  }

  void restart() {
    model_.resetGame();
    direction_ = {0, -1};
    model_.setState(Snake::MOVING);
    model_.setPause(false);
    nextStep_ = std::chrono::steady_clock::now() + currentInterval();
  }

  void togglePause() {
    if (model_.getState() == Snake::MOVING) {
      model_.setState(Snake::GAME_PAUSE);
      model_.setPause(true);
    } else if (model_.getState() == Snake::GAME_PAUSE) {
      model_.setState(Snake::MOVING);
      model_.setPause(false);
      nextStep_ = std::chrono::steady_clock::now() + currentInterval();
    }
  }

  void accelerate() {
    model_.moveSnake(direction_);
    if (model_.getState() == Snake::MOVING) {
      auto interval = currentInterval();
      nextStep_ = std::chrono::steady_clock::now() + interval / 2;
    }
  }

  void setDirection(const Point& newDirection) {
    if (isOpposite(direction_, newDirection)) return;
    direction_ = newDirection;
  }

  bool isOpposite(const Point& lhs, const Point& rhs) const {
    return lhs.x + rhs.x == 0 && lhs.y + rhs.y == 0;
  }

  std::chrono::milliseconds currentInterval() const {
    const auto& gameInfo = model_.getGameInfo();
    int base = std::max(kMinIntervalMs, gameInfo.speed);
    return std::chrono::milliseconds(base);
  }

  SnakeModel model_;
  Point direction_;
  std::chrono::steady_clock::time_point nextStep_;
};

class TetrisCliGame {
 public:
  TetrisCliGame() {
    model_.setState(Tetris::INITIAL);
    model_.setPause(false);
    nextDrop_ = std::chrono::steady_clock::now() + currentInterval();
  }

  void handleAction(UserAction_t action) {
    auto state = model_.getState();
    switch (action) {
      case Start:
        if (state == Tetris::INITIAL) {
          start();
        } else if (state == Tetris::GAMEOVER || state == Tetris::WIN) {
          restart();
        }
        break;
      case Pause:
        if (state == Tetris::MOVING || state == Tetris::GAME_PAUSE)
          togglePause();
        break;
      case Left:
      case Right:
        if (state == Tetris::MOVING) {
          model_.moveBlock(action);
          nextDrop_ = std::chrono::steady_clock::now() + currentInterval();
        }
        break;
      case Down:
        if (state == Tetris::MOVING) {
          model_.moveBlock(Down);
          nextDrop_ = std::chrono::steady_clock::now() + currentInterval();
        }
        break;
      case Action:
        if (state == Tetris::MOVING) model_.rotateBlock();
        break;
      case Up:
      case Terminate:
        break;
    }
  }

  void update() {
    if (model_.getState() != Tetris::MOVING) return;

    auto now = std::chrono::steady_clock::now();
    if (now >= nextDrop_) {
      model_.moveBlockDownOneStep();
      if (model_.getState() == Tetris::MOVING) {
        nextDrop_ = now + currentInterval();
      }
    }
  }

  const GameInfo_t& info() { return model_.getGameInfo(); }
  Tetris::Status status() const { return model_.getState(); }

 private:
  void start() {
    model_.setState(Tetris::MOVING);
    model_.setPause(false);
    nextDrop_ = std::chrono::steady_clock::now() + currentInterval();
  }

  void restart() {
    model_.resetGame();
    model_.setState(Tetris::MOVING);
    model_.setPause(false);
    nextDrop_ = std::chrono::steady_clock::now() + currentInterval();
  }

  void togglePause() {
    if (model_.getState() == Tetris::MOVING) {
      model_.setState(Tetris::GAME_PAUSE);
      model_.setPause(true);
    } else if (model_.getState() == Tetris::GAME_PAUSE) {
      model_.setState(Tetris::MOVING);
      model_.setPause(false);
      nextDrop_ = std::chrono::steady_clock::now() + currentInterval();
    }
  }

  std::chrono::milliseconds currentInterval() {
    const auto& gameInfo = model_.getGameInfo();
    int level = std::max(0, gameInfo.level);
    int base =
        std::max(kMinIntervalMs, kTetrisBaseSpeed - level * kTetrisSpeedStep);
    return std::chrono::milliseconds(base);
  }

  TetrisModel model_;
  std::chrono::steady_clock::time_point nextDrop_;
};

enum class MenuChoice { Snake, Tetris, Exit };

MenuChoice showMainMenu() {
  nodelay(stdscr, FALSE);
  keypad(stdscr, TRUE);

  while (true) {
    erase();
    box(stdscr, 0, 0);

    mvprintw(5, 10, "Brick Game CLI");
    mvprintw(7, 8, "1. Snake");
    mvprintw(8, 8, "2. Tetris");
    mvprintw(9, 8, "ESC - Exit");

    refresh();

    int ch = getch();
    if (ch == '1') {
      flushinp();
      nodelay(stdscr, TRUE);
      return MenuChoice::Snake;
    }
    if (ch == '2') {
      flushinp();
      nodelay(stdscr, TRUE);
      return MenuChoice::Tetris;
    }
    if (ch == 27 || ch == 'q' || ch == 'Q') {
      nodelay(stdscr, TRUE);
      return MenuChoice::Exit;
    }
  }
}

void handleSnakeInput(int ch, SnakeCliGame& game, bool& exitRequested) {
  switch (ch) {
    case KEY_LEFT:
      game.handleAction(Left);
      break;
    case KEY_RIGHT:
      game.handleAction(Right);
      break;
    case KEY_UP:
      game.handleAction(Up);
      break;
    case KEY_DOWN:
      game.handleAction(Down);
      break;
    case ' ':
      game.handleAction(Action);
      break;
    case 'p':
    case 'P':
      game.handleAction(Pause);
      break;
    case 's':
    case 'S':
      game.handleAction(Start);
      break;
    case 27:
      exitRequested = true;
      break;
    default:
      break;
  }
}

void handleTetrisInput(int ch, TetrisCliGame& game, bool& exitRequested) {
  switch (ch) {
    case KEY_LEFT:
      game.handleAction(Left);
      break;
    case KEY_RIGHT:
      game.handleAction(Right);
      break;
    case KEY_DOWN:
      game.handleAction(Down);
      break;
    case ' ':
      game.handleAction(Action);
      break;
    case 'p':
    case 'P':
      game.handleAction(Pause);
      break;
    case 's':
    case 'S':
      game.handleAction(Start);
      break;
    case 27:
      exitRequested = true;
      break;
    default:
      break;
  }
}

void runSnakeGame(NcursesFrontend& frontend) {
  SnakeCliGame game;
  frontend.resetGameScreen();
  bool exitRequested = false;

  while (!exitRequested) {
    auto frameStart = std::chrono::steady_clock::now();

    int ch;
    while ((ch = getch()) != ERR) {
      handleSnakeInput(ch, game, exitRequested);
      if (exitRequested) break;
    }

    game.update();
    frontend.drawSnake(game.info(), game.status());

    auto frameEnd = frameStart + 16ms;
    auto now = std::chrono::steady_clock::now();
    if (now < frameEnd) std::this_thread::sleep_until(frameEnd);
  }

  frontend.resetGameScreen();
}

void runTetrisGame(NcursesFrontend& frontend) {
  TetrisCliGame game;
  frontend.resetGameScreen();
  bool exitRequested = false;

  while (!exitRequested) {
    auto frameStart = std::chrono::steady_clock::now();

    int ch;
    while ((ch = getch()) != ERR) {
      handleTetrisInput(ch, game, exitRequested);
      if (exitRequested) break;
    }

    game.update();
    frontend.drawTetris(game.info(), game.status());

    auto frameEnd = frameStart + 16ms;
    auto now = std::chrono::steady_clock::now();
    if (now < frameEnd) std::this_thread::sleep_until(frameEnd);
  }

  frontend.resetGameScreen();
}

}  // namespace

int main() {
  NcursesFrontend frontend;
  frontend.init();

  MenuChoice choice;
  do {
    choice = showMainMenu();
    switch (choice) {
      case MenuChoice::Snake:
        runSnakeGame(frontend);
        break;
      case MenuChoice::Tetris:
        runTetrisGame(frontend);
        break;
      case MenuChoice::Exit:
        break;
    }
  } while (choice != MenuChoice::Exit);

  frontend.cleanup();
  return 0;
}
