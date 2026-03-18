CXX = g++
CXXFLAGS = -std=c++20
COVERAGE_FLAGS = --coverage -g -O0

# Qt6 настройки
QT_INCLUDE = $(shell pkg-config --cflags Qt6Core Qt6Gui Qt6Widgets Qt6Test)
QT_LIBS = $(shell pkg-config --libs Qt6Core Qt6Gui Qt6Widgets Qt6Test)
MOC = $(shell pkg-config --variable=libexecdir Qt6Core)/moc

# Google Test
GTEST_LIBS = -lgtest -lgtest_main -pthread

# Директории
SRC_DIR = .
BUILD_DIR = build
COVERAGE_DIR = $(BUILD_DIR)/coverage
GCOV_REPORT_DIR = $(BUILD_DIR)/gcov_report

# Исходники для тестирования с покрытием
SNAKE_SOURCES = brick_game/snake/SnakeController.cpp \
                brick_game/snake/SnakeModel.cpp \
                brick_game/helpers/BrickGameModelHelpers.cpp

TEST_SOURCES = test/SnakeTest.cpp \
               test/ControllerTest.cpp

# MOC файлы (для Qt классов с Q_OBJECT)
MOC_HEADERS = brick_game/snake/SnakeController.hpp
MOC_SOURCES = $(patsubst %.hpp,$(COVERAGE_DIR)/moc_%.cpp,$(notdir $(MOC_HEADERS)))

# Объектные файлы для coverage
SNAKE_OBJECTS_COV = $(patsubst %.cpp,$(COVERAGE_DIR)/%.o,$(SNAKE_SOURCES))
TEST_OBJECTS_COV = $(patsubst %.cpp,$(COVERAGE_DIR)/%.o,$(TEST_SOURCES))
MOC_OBJECTS_COV = $(patsubst %.cpp,%.o,$(MOC_SOURCES))

# Include директории
INCLUDE_DIRS = -I brick_game/snake \
               -I brick_game/tetris \
               -I brick_game/helpers \
               -I inc

.PHONY: all clean test_coverage coverage

all: test_coverage

# Создание директорий
$(COVERAGE_DIR):
	mkdir -p $(COVERAGE_DIR)
	mkdir -p $(COVERAGE_DIR)/brick_game/snake
	mkdir -p $(COVERAGE_DIR)/brick_game/helpers
	mkdir -p $(COVERAGE_DIR)/test

$(GCOV_REPORT_DIR):
	mkdir -p $(GCOV_REPORT_DIR)

# Генерация MOC файлов
$(COVERAGE_DIR)/moc_SnakeController.cpp: brick_game/snake/SnakeController.hpp | $(COVERAGE_DIR)
	$(MOC) $(INCLUDE_DIRS) $(QT_INCLUDE) $< -o $@

# Компиляция MOC файлов
$(COVERAGE_DIR)/moc_%.o: $(COVERAGE_DIR)/moc_%.cpp
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) $(INCLUDE_DIRS) $(QT_INCLUDE) -c $< -o $@

# Компиляция исходников Snake с coverage
$(COVERAGE_DIR)/%.o: %.cpp | $(COVERAGE_DIR)
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) $(INCLUDE_DIRS) $(QT_INCLUDE) -c $< -o $@

# Сборка тестов с coverage
test_coverage: $(MOC_SOURCES) $(SNAKE_OBJECTS_COV) $(TEST_OBJECTS_COV) $(MOC_OBJECTS_COV)
	$(CXX) $(COVERAGE_FLAGS) $(SNAKE_OBJECTS_COV) $(TEST_OBJECTS_COV) $(MOC_OBJECTS_COV) \
		$(QT_LIBS) $(GTEST_LIBS) -o $(COVERAGE_DIR)/SnakeTests_coverage

# Генерация отчета о покрытии
coverage: test_coverage | $(GCOV_REPORT_DIR)
	cd $(COVERAGE_DIR) && ./SnakeTests_coverage
	echo "Используем gcovr для генерации отчета..."; \
	gcovr --root $(SRC_DIR) \
				--object-directory $(COVERAGE_DIR) \
				--filter "brick_game/snake/.*" \
				--exclude-unreachable-branches \
				--exclude-throw-branches \
				--exclude ".*moc_.*" \
				--html --html-details \
				--output $(GCOV_REPORT_DIR)/index.html \
				--print-summary; \
	echo "Отчет о покрытии создан в: $(GCOV_REPORT_DIR)/index.html"

# Очистка
clean:
	rm -rf $(BUILD_DIR)
	find . -name "*.gcda" -delete
	find . -name "*.gcno" -delete

install:
	sudo apt install clang cmake build-essential qt6-base-dev libgtest-dev libgmock-dev libncurses-dev pkg-config gcovr

uninstall:
	sudo apt remove build-essential qt6-base-dev libgtest-dev libgmock-dev libncurses-dev pkg-config gcovr