cmake_minimum_required(VERSION 3.16)
project(DungeonEditor)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.13.0
)
FetchContent_MakeAvailable(googletest)

include_directories(${CMAKE_SOURCE_DIR}/src)

add_executable(dungeon_editor
    src/main.cpp
    src/npc.cpp
    src/factory.cpp
    src/visitor.cpp
    src/observer.cpp
    src/dungeon_editor.cpp
)

add_executable(test_dungeon 
    tests/test_dungeon.cpp
    src/npc.cpp
    src/factory.cpp
    src/visitor.cpp
    src/observer.cpp
    src/dungeon_editor.cpp
)

target_link_libraries(test_dungeon gtest gtest_main)

enable_testing()
add_test(NAME test_dungeon COMMAND test_dungeon)