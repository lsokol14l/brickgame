cmake_minimum_required(VERSION 3.16)
project(BrickGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (CMAKE_CXX_COMPILER_ID MATCHES "Clang" OR CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Поиск Qt6
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Test)

# Поиск GoogleTest
find_package(GTest REQUIRED)

# Poisk ncurses dlya CLI
find_package(Curses REQUIRED)

# 1. БИБЛИОТЕКА ЗМЕЙКИ (бэкенд)
add_library(snake_backend STATIC
    brick_game/snake/SnakeController.cpp
    brick_game/snake/SnakeModel.cpp
    brick_game/helpers/BrickGameModelHelpers.cpp  
)

add_library(tetris_backend STATIC
    brick_game/tetris/TetrisController.cpp
    brick_game/tetris/TetrisModel.cpp
    brick_game/helpers/BrickGameModelHelpers.cpp  
)

# Include директории для библиотеки
target_include_directories(snake_backend PUBLIC
    brick_game/snake
    brick_game/helpers
)

target_include_directories(tetris_backend PUBLIC
    brick_game/tetris
    brick_game/helpers
)

target_link_libraries(snake_backend Qt6::Core Qt6::Gui Qt6::Widgets)
target_link_libraries(tetris_backend Qt6::Core Qt6::Gui Qt6::Widgets)

# Исходные файлы
set(SOURCES
    gui/desktop/Brick_Game_Desktop.cpp
    gui/desktop/widgets/MainWindow.cpp
    gui/desktop/widgets/MainMenu.cpp
    gui/desktop/tetris/TetrisWidget.cpp
    gui/desktop/snake/SnakeView.cpp
    gui/desktop/helpers/GameGraphicsHelper.cpp
)

# Заголовочные файлы
set(HEADERS
    gui/desktop/inc/MainWindow.hpp
    gui/desktop/inc/MainMenu.hpp
    gui/desktop/tetris/TetrisWidget.hpp
    gui/desktop/snake/SnakeView.hpp
    gui/desktop/helpers/GameGraphicsHelper.hpp
)

# Создаем исполняемый файл
add_executable(BrickGameDesktop ${SOURCES} ${HEADERS})

# Подключаем Qt6
target_link_libraries(BrickGameDesktop Qt6::Core Qt6::Widgets snake_backend tetris_backend)

# CLI
add_executable(BrickGameCLI
    gui/cli/BrickGameCLI.cpp
    brick_game/snake/SnakeModel.cpp
    brick_game/tetris/TetrisModel.cpp
    brick_game/helpers/BrickGameModelHelpers.cpp
)

target_include_directories(BrickGameCLI PRIVATE
    inc
    brick_game/snake
    brick_game/tetris
    brick_game/helpers
    ${CURSES_INCLUDE_DIRS}
)

target_link_libraries(BrickGameCLI ${CURSES_LIBRARIES})

# ТЕСТЫ
# Файлы с тестами
set(TEST_SOURCES
    test/SnakeTest.cpp
    test/ControllerTest.cpp
)

# Создаем исполняемый файл для тестов
add_executable(SnakeTests ${TEST_SOURCES})

# Подключаем зависимости для тестов
target_include_directories(SnakeTests PRIVATE
    brick_game/snake
    brick_game/helpers
    src/test
)

target_link_libraries(SnakeTests 
    GTest::gtest 
    GTest::gtest_main 
    Qt6::Core 
    Qt6::Test
    snake_backend
)

add_custom_target(test
    COMMENT "Running Snake tests"
    DEPENDS SnakeTests
    COMMAND $<TARGET_FILE:SnakeTests>
)

add_custom_target(run
    COMMENT "Building and running brick_game"
    DEPENDS BrickGameDesktop
    COMMAND $<TARGET_FILE:BrickGameDesktop>
)

add_custom_target(run_cli
    COMMENT "Building and running brick_game"
    DEPENDS BrickGameCLI
    COMMAND $<TARGET_FILE:BrickGameCLI>
)

add_custom_target(dvi
    COMMAND doxygen ../docs/Doxyfile 
)