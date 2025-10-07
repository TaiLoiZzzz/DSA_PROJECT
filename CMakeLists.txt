cmake_minimum_required(VERSION 3.15)
project(CountMinSketchWiki LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cms
    src/main.cpp
    src/cms.cpp
    src/text_processor.cpp
)

if(MSVC)
    target_compile_options(cms PRIVATE /W4)
else()
    target_compile_options(cms PRIVATE -Wall -Wextra -Wpedantic)
endif()

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)
