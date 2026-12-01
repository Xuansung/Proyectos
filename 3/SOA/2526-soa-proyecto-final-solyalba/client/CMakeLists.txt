cmake_minimum_required(VERSION 3.5)
project(ClientCheddar VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

set_source_files_properties(../ui/client.ui PROPERTIES SKIP_AUTOUIC OFF)
set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/../ui")

add_executable(${PROJECT_NAME}
    main.cpp
    client.cpp
    client.h
    ../ui/client.ui
    ../core/task.cpp
    ../core/task.h
    qcustomplot.cpp
    qcustomplot.h
    resources.qrc
)

target_include_directories(${PROJECT_NAME} PRIVATE 
    ${CMAKE_CURRENT_BINARY_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}       
    ${CMAKE_CURRENT_SOURCE_DIR}/..    
    ${CMAKE_CURRENT_SOURCE_DIR}/../core 
)

find_package(Qt5 REQUIRED COMPONENTS Widgets Sql Network PrintSupport)
target_link_libraries(${PROJECT_NAME} PRIVATE 
    Qt5::Widgets 
    Qt5::Network 
    Qt5::PrintSupport
    Qt5::Sql
)
