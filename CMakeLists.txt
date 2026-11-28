cmake_minimum_required(VERSION 3.16)
project(distribution_kaf LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 REQUIRED COMPONENTS Core Widgets)

find_package(PkgConfig REQUIRED)
pkg_check_modules(QWT REQUIRED IMPORTED_TARGET Qt5Qwt6)

add_executable(distribution_kaf
    main.cpp
    mainwindow.cpp   mainwindow.h
    mainwindow.ui
    binom_dist.cpp   binom_dist.hpp
)

target_link_libraries(distribution_kaf PRIVATE
    Qt5::Widgets
    PkgConfig::QWT
)