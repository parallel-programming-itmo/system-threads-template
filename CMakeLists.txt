cmake_minimum_required(VERSION 3.23)

project(
    system-threads
    VERSION 0.0.1
    LANGUAGES CXX
)

include_directories(
    ${PROJECT_SOURCE_DIR}/include
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_COMPILER_WARNING_AS_ERROR ON)

find_package(Threads REQUIRED)

add_executable(lab
    src/main.cpp
    src/monte_carlo.cpp
)
target_link_libraries(lab PRIVATE Threads::Threads)
