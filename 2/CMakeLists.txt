cmake_minimum_required(VERSION 3.16)

project(Wordclass LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    main.cpp
        simple_class.cpp
        head.hpp
        complex_class.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})