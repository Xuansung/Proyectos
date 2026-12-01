cmake_minimum_required(VERSION 3.5)
project(MiProyecto VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 COMPONENTS Core REQUIRED)
find_package(Threads REQUIRED)

add_executable(${PROJECT_NAME}
    main.cpp
    d_c.cpp
    functions.cpp
    functions.h
    README.md
    statisticstask.h statisticstask.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Core Threads::Threads)