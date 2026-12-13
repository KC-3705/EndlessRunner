cmake_minimum_required(VERSION 4.3.0)
project(PROJECTNAME VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include_directories(include)

link_libraries(raylib)
add_executable(${PROJECT_NAME} src/main.cpp
src/data.cpp
src/pipeLine.cpp
)