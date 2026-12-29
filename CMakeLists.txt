cmake_minimum_required(VERSION 3.16)
project(LearningTinyrenderer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB TINY_RENDERER_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(tinyrenderer ${TINY_RENDERER_SOURCES})
target_include_directories(tinyrenderer PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

if(MSVC)
    target_compile_options(tinyrenderer PRIVATE /W3)
else()
    target_compile_options(tinyrenderer PRIVATE -Wall -Wextra)
endif()
