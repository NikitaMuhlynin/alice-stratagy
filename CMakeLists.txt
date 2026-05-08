cmake_minimum_required(VERSION 3.16)

project(Alice-stratagy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(task
    src/main.cpp

    src/Bot/AliceStratagy.cpp
    src/Bot/BotContext.cpp

    src/DungeonSimulation/Dungeon.cpp
    src/DungeonSimulation/ResourceCatalog.cpp
    src/DungeonSimulation/Room.cpp

    src/Parser/DungeonParser.cpp
    src/Parser/InputError.cpp
)

target_include_directories(task PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/Bot
    ${CMAKE_CURRENT_SOURCE_DIR}/include/DungeonSimulation
    ${CMAKE_CURRENT_SOURCE_DIR}/include/Parser
)

if (MSVC)
    target_compile_options(task PRIVATE /W4)
else()
    target_compile_options(task PRIVATE -Wall -Wextra -pedantic)
endif()