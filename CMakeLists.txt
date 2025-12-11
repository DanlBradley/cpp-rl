cmake_minimum_required(VERSION 4.0)
project(cpp_rl)

set(CMAKE_CXX_STANDARD 26)

add_executable(cpp_rl
        ch-02/k_armed_bandit.cpp
        ch-03/test.cpp
        main.cpp
        helpers/random.cpp
        helpers/helpers.h
        helpers/io.cpp)
