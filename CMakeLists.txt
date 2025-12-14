cmake_minimum_required(VERSION 3.30)
project(AUTOMATES C)

set(CMAKE_C_STANDARD 11)

add_executable(AUTOMATES cmake-build-debug/main.c cmake-build-debug/graphe.c cmake-build-debug/graphe.h)
