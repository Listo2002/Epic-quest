cmake_minimum_required(VERSION 3.16)
project(epic-quest C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(epic-quest
    src/main.c
    src/game.c
    src/story.c
    src/input.c
    src/save.c
)

if(MSVC)
    target_compile_options(epic-quest PRIVATE /W4)
else()
    target_compile_options(epic-quest PRIVATE
        -Wall -Wextra -Wpedantic -Werror)
endif()

# Copia los datos junto al ejecutable para poder lanzarlo desde build/
add_custom_command(TARGET epic-quest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/data $<TARGET_FILE_DIR:epic-quest>/data)

enable_testing()
add_test(NAME playthrough
         COMMAND ${CMAKE_SOURCE_DIR}/tests/run_tests.sh
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
set_tests_properties(playthrough PROPERTIES
    ENVIRONMENT "EPIC_QUEST_BIN=$<TARGET_FILE:epic-quest>")
