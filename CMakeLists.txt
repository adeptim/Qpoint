cmake_minimum_required(VERSION 3.22)
project(snake_cpp)

set(CMAKE_CXX_STANDARD 20)

# Находим Qt6
find_package(Qt6 COMPONENTS Widgets Core Gui REQUIRED)


add_executable(snake_cpp
        main.cpp
        src/snake.cpp
        src/snake.h

)

# Линковка с Qt6
target_link_libraries(snake_cpp PRIVATE Qt6::Widgets Qt6::Core Qt6::Gui)
