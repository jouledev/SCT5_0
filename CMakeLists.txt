cmake_minimum_required(VERSION 3.16)
project(PiQtApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_executable(PiQtApp main.cpp)
target_link_libraries(PiQtApp PRIVATE Qt6::Widgets)