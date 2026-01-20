cmake_minimum_required(VERSION 3.16)
project(Tax_service_time LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
        main_thread.cpp
)
add_executable(${PROJECT_NAME} ${SOURCES})