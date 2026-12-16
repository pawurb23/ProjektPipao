cmake_minimum_required(VERSION 4.4)
project(Projekt)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        Charts
        Sql
        REQUIRED)

add_executable(Projekt main.cpp
        src/model/WynikiOperacji.h
        src/model/Plywanie.h
        src/model/Silownia.h
        src/model/OkresPrzygotowawczy.h
        src/model/Analityka.h
        src/model/Silownia.h
        src/dane/BazaDanych.cpp
        src/dane/BazaDanych.h
        src/dane/RepOkresow.cpp
        src/dane/RepOkresow.h
        src/dane/RepSilownia.cpp
        src/dane/RepSilownia.h
        src/dane/RepPlywanie.cpp
        src/dane/RepPlywanie.h)

target_link_libraries(Projekt PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Charts
        Qt6::Sql
)
