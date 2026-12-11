cmake_minimum_required(VERSION 4.4)
project(TaskManager C)

set(CMAKE_C_STANDARD 11)

add_executable(TaskManager
        main.c
        transaction.c
        storage.c
)