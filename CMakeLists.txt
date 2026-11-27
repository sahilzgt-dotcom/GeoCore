
cmake_minimum_required(VERSION 3.20)

project(GeoCore VERSION 0.1.0 LANGUAGES CXX)

# Our reusable, header-only geometry library
add_library(GeoCore INTERFACE)

# Alias used by applications that consume our library
add_library(GeoCore::GeoCore ALIAS GeoCore)

target_include_directories(GeoCore INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(GeoCore INTERFACE cxx_std_17)

# Example executable
add_executable(point_demo examples/point_demo.cpp)

target_link_libraries(point_demo PRIVATE GeoCore::GeoCore)
add_executable(exception_demo examples/exception_demo.cpp)
# Compiler warnings
if(MSVC)
    target_compile_options(point_demo PRIVATE /W4 /permissive-)
else()
    target_compile_options(point_demo PRIVATE -Wall -Wextra -Wpedantic)
endif()
