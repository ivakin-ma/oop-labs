cmake_minimum_required(VERSION 3.16)

project(phonebook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    main.cpp
    func.cpp
        head.hpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(phonebook PRIVATE ${READLINE_INCLUDE_DIRS})
target_link_directories(phonebook  PRIVATE ${READLINE_LIBRARY_DIRS})
target_link_libraries(phonebook    PRIVATE ${READLINE_LIBRARIES})
