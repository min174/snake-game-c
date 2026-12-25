cmake_minimum_required(VERSION 4.0)
project(snake C)

set(CMAKE_C_STANDARD 11)

add_executable(untitled src/main.c
        src/main.c
        src/gameplay.c
        src/menu.c
        include/gameplay.h
        include/menu.h
)

# only copy the starting leaderboard once, so reloading CMake doesn't wipe saved scores
if (NOT EXISTS ${CMAKE_BINARY_DIR}/leaderboard.txt)
    file(COPY data/leaderboard.txt DESTINATION ${CMAKE_BINARY_DIR})
endif()
