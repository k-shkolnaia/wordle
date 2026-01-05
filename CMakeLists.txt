cmake_minimum_required(VERSION 4.0)
project(wordle)

set(CMAKE_CXX_STANDARD 20)

add_executable(wordle main.cpp
        input_handler.h
        input_handler.cpp
        game.cpp
        game.h
        constants.h
        interface.h
        interface.cpp
        logger.cpp
        logger.h
)
