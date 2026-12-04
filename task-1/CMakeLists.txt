cmake_minimum_required(VERSION 3.16)
project(Task3Variant14 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
    add_compile_options(/utf-8 /W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()
add_library(Library STATIC
    lib/src/Generator.cpp
    lib/src/RandomGenerator.cpp
    lib/src/ConstGenerator.cpp
    lib/src/IStreamGenerator.cpp
    lib/src/Matrix.cpp
    lib/src/Exercise.cpp
    lib/src/Task1.cpp
    lib/src/Task2.cpp)
target_include_directories(Library PUBLIC lib/include)
add_executable(ConsoleApplication console_application/main.cpp)
target_link_libraries(ConsoleApplication PRIVATE Library)
add_executable(Tests tests/tests.cpp)
target_link_libraries(Tests PRIVATE Library)
enable_testing()
foreach(group matrix generators task1 task2)
    add_test(NAME ${group} COMMAND Tests ${group})
endforeach()
