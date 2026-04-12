cmake_minimum_required(VERSION 3.10)
project(ex)

set(EX_SRC_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/efuse_check.cpp
)

add_executable(ex ${EX_SRC_FILES})

target_include_directories(ex
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)                                                                   
