cmake_minimum_required(VERSION 3.16)
project(tax_service LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
#set(CMAKE_CXX_EXTENSIONS OFF) //a

set(SOURCES
        main.cpp
)
add_executable(${PROJECT_NAME} ${SOURCES})

# include paths для заголовков
#target_include_directories(app PRIVATE
#        ${CMAKE_CURRENT_SOURCE_DIR}/
#        ${CMAKE_CURRENT_SOURCE_DIR}/repository
#        ${CMAKE_CURRENT_SOURCE_DIR}/service
#)
