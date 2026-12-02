# Minimum required CMake version 
cmake_minimum_required(VERSION 3.16)

# Project name, version, and programming language
project(GrocerPOS VERSION 1.0.0 LANGUAGES CXX)

# Require the C++17 language standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Create the application executable
add_executable(GrocerPOS
    src/main.cpp
    src/domain/Product.cpp
)

# Specify where the project header files are located
target_include_directories(GrocerPOS PRIVATE include)

# Enable compiler warnings for GCC and Clang
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(GrocerPOS PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()