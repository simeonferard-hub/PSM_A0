cmake_minimum_required(VERSION 3.16)
project(double_slit_c C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

option(ENABLE_COVERAGE "Enable gcov coverage" OFF)
option(BUILD_GUI "Build the 2D Raylib app" ON)

include(FetchContent)

add_library(qmath STATIC src/math/qcomplex.c src/math/qvec2.c)
target_include_directories(qmath PUBLIC src/math)
if(UNIX)
    target_link_libraries(qmath PUBLIC m)
endif()

add_library(qservices STATIC src/services/validation.c src/services/simulation.c)
target_include_directories(qservices PUBLIC src/services)
target_link_libraries(qservices PUBLIC qmath)

if(ENABLE_COVERAGE)
    target_compile_options(qmath PRIVATE --coverage -O0 -g)
    target_link_options(qmath PUBLIC --coverage)
    target_compile_options(qservices PRIVATE --coverage -O0 -g)
    target_link_options(qservices PUBLIC --coverage)
endif()

if(BUILD_GUI)
    find_package(raylib QUIET)
    if(NOT raylib_FOUND)
        FetchContent_Declare(
                raylib
                GIT_REPOSITORY https://github.com/raysan5/raylib.git
                GIT_TAG 5.5
                GIT_SHALLOW TRUE
        )
        set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(raylib)
    endif()

    add_executable(double_slit src/main.c src/gui/gui.c)
    target_include_directories(double_slit PRIVATE src/gui)
    target_link_libraries(double_slit PRIVATE qservices raylib)
endif()

FetchContent_Declare(
        unity
        GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
        GIT_TAG v2.6.0
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(unity)

enable_testing()

add_executable(test_math tests/test_math.c)
target_link_libraries(test_math PRIVATE qmath unity)
add_test(NAME math_framework_tests COMMAND test_math)

add_executable(test_services tests/test_services.c)
target_link_libraries(test_services PRIVATE qservices unity)
add_test(NAME services_logic_tests COMMAND test_services