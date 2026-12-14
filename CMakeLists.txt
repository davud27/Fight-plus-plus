#Minimum Version and project name
cmake_minimum_required(VERSION 3.20)
project(FightPlusPlus CXX)

#C++ Standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#Find Raylib
find_package(raylib REQUIRED)

#the executable
add_executable(fight src/main.cpp src/Player.cpp)
#Link raylib
target_link_libraries(fight PRIVATE raylib)
target_compile_options(fight PRIVATE -Wall -Wextra)
