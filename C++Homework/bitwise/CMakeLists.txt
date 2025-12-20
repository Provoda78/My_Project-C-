cmake_minimum_required(VERSION 3.20)

set(TARGET "bitwise")

set(SOURCES
    bitwise.cpp
    
)

project(${TARGET} CXX)

add_executable(${TARGET} ${SOURCES})

install(TARGETS ${TARGET})