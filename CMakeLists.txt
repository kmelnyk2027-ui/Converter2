cmake_minimum_required(VERSION 3.16)
project(Converter VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(Converter
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    converter.cpp
    converter.h
)

target_link_libraries(Converter PRIVATE Qt6::Widgets)
