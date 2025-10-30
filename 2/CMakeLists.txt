cmake_minimum_required(VERSION 3.16)

project(Wordclass LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    main.cpp
    func.cpp
        head.hpp
)

add_executable(${PROJECT_NAME} ${SOURCES})