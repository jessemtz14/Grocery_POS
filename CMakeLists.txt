# Minimum required CMake version 
cmake_minimum_required(VERSION 3.16)

# Project name, version, and programming language
project(GrocerPOS VERSION 1.0.0 LANGUAGES CXX)

# Require the C++17 language standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

# Create the application executable
add_executable(GrocerPOS
    src/main.cpp
    src/domain/Product.cpp
    src/domain/ProductCatalog.cpp
    src/domain/CartItem.cpp
    src/domain/ShoppingCart.cpp
)


# Specify where the project header files are located
target_include_directories(GrocerPOS PRIVATE include)

add_executable(ProductCatalogTest
    tests/ProductCatalogTest.cpp
    src/domain/Product.cpp
    src/domain/ProductCatalog.cpp
)
target_include_directories(ProductCatalogTest PRIVATE include)
add_test(NAME ProductCatalogTest COMMAND ProductCatalogTest)

add_executable(CartItemTest
    tests/CartItemTest.cpp
    src/domain/Product.cpp
    src/domain/CartItem.cpp
)
target_include_directories(CartItemTest PRIVATE include)
add_test(NAME CartItem COMMAND CartItemTest)


add_executable(ShoppingCartTest
    tests/ShoppingCartTest.cpp
    src/domain/Product.cpp
    src/domain/CartItem.cpp
    src/domain/ShoppingCart.cpp
)
target_include_directories(ShoppingCartTest PRIVATE include)
add_test(NAME ShoppingCartTest COMMAND ShoppingCartTest)

# Enable compiler warnings for GCC and Clang
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(GrocerPOS PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()