cmake_minimum_required(VERSION 3.16)
project(SCT5_0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_executable(SCT5_0 main.cpp)
target_link_libraries(SCT5_0 PRIVATE Qt6::Widgets)