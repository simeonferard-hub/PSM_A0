cmake_minimum_required(VERSION 3.16)
project(PSM_A0 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

include(FetchContent)

add_library(qmath STATIC src/math/qcomplex.c src/math/qvec2.c)
target_include_directories(qmath PUBLIC src/math)
if(UNIX)
    target_link_libraries(qmath PUBLIC m)
endif()

FetchContent_Declare(
        unity
        GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
        GIT_TAG v2.6.0
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(unity)

target_compile_definitions(unity PUBLIC UNITY_INCLUDE_DOUBLE)

enable_testing()
add_executable(test_math tests/test_math.c)
target_link_libraries(test_math PRIVATE qmath unity)
add_test(NAME math_framework_tests COMMAND test_math)