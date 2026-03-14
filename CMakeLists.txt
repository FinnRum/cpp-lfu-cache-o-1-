cmake_minimum_required(VERSION 3.30)
project(cpp-lfu-cache-o-1)

set(CMAKE_CXX_STANDARD 20)

add_executable(lfu_cache src/main.cpp
        src/lfu_cache.cpp)
