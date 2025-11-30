cmake_minimum_required(VERSION 3.10)
project(DungeonEditor)

set(CMAKE_CXX_STANDARD 17)

# Указываем компилятору путь к заголовочным файлам
include_directories(include)

# Создаем исполняемый файл
add_executable(dungeon_editor
    main.cpp
    src/npc.cpp
)