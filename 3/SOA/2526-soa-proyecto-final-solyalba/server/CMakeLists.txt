cmake_minimum_required(VERSION 3.5)
project(SimulationServer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets Network Sql)


add_executable(${PROJECT_NAME}
    main_server.cpp     
    simulationserver.cpp
    simulationserver.h
    ../core/bbdd.cpp
    ../core/task.cpp
    ../core/bbdd.h
    ../core/task.h
    ../ui/mainwindow.ui
)

target_include_directories(${PROJECT_NAME} PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(${PROJECT_NAME} PRIVATE 
    Qt5::Widgets 
    Qt5::Network 
    Qt5::Sql
)