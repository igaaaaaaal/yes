cmake_minimum_required(VERSION 3.22.1)
project("khnative")

add_library(khnative SHARED
    jel.cpp
)

find_library(log-lib log)

target_link_libraries(khnative
    ${log-lib}
)