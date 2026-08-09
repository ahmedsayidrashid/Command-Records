cmake_minimum_required(VERSION 3.16)
project(cmd_records VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cmd_records src/main.cpp)

install(TARGETS cmd_records RUNTIME DESTINATION bin)
