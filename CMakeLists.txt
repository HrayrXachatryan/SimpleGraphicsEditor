cmake_minimum_required(VERSION 3.5)

project(SimpleGraphicsEditor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 COMPONENTS Widgets REQUIRED)

add_executable(SimpleGraphicsEditor
    main.cpp
    MainWindow.h
    MainWindow.cpp
    DrawingWidget.h
    DrawingWidget.cpp
    resources.qrc
)

target_link_libraries(SimpleGraphicsEditor
    Qt5::Widgets
)


