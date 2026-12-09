# Minimum required CMake version 
cmake_minimum_required(VERSION 3.16)

# Project name, version, and programming language
project(GrocerPOS VERSION 1.0.0 LANGUAGES CXX)

find_package(SQLite3 REQUIRED)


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
    src/domain/PricingEngine.cpp
    src/domain/CheckoutService.cpp
    src/domain/ReceiptGenerator.cpp
    src/persistence/DatabaseManager.cpp
    src/persistence/SaleRepository.cpp
    src/persistence/ProductRepository.cpp
)

target_link_libraries(GrocerPOS PRIVATE SQLite3::SQLite3)
# Specify where the project header files are located
target_include_directories(GrocerPOS PRIVATE include)

add_executable(DatabaseManagerTest
    tests/DatabaseManagerTest.cpp
    src/persistence/DatabaseManager.cpp
)
target_include_directories(DatabaseManagerTest PRIVATE include)
target_link_libraries(DatabaseManagerTest PRIVATE SQLite3::SQLite3)
add_test(NAME DatabaseManagerTest COMMAND DatabaseManagerTest)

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


add_executable(PricingEngineTest
    tests/PricingEngineTest.cpp
    src/domain/Product.cpp
    src/domain/CartItem.cpp
    src/domain/ShoppingCart.cpp
    src/domain/PricingEngine.cpp
)
target_include_directories(PricingEngineTest PRIVATE include)
add_test(NAME PricingEngineTest COMMAND PricingEngineTest)

add_executable(CheckoutServiceTest
    tests/CheckoutServiceTest.cpp
    src/domain/Product.cpp
    src/domain/CartItem.cpp
    src/domain/ShoppingCart.cpp
    src/domain/PricingEngine.cpp
    src/domain/CheckoutService.cpp
    src/domain/ReceiptGenerator.cpp
)
target_include_directories(CheckoutServiceTest PRIVATE include)
add_test(NAME CheckoutServiceTest COMMAND CheckoutServiceTest)


add_executable(SaleRepositoryTest
    tests/SaleRepositoryTest.cpp
    src/domain/Product.cpp
    src/domain/CartItem.cpp
    src/domain/ShoppingCart.cpp
    src/domain/PricingEngine.cpp
    src/domain/CheckoutService.cpp
    src/persistence/DatabaseManager.cpp
    src/persistence/SaleRepository.cpp
)
target_include_directories(SaleRepositoryTest PRIVATE include)
target_link_libraries(SaleRepositoryTest PRIVATE SQLite3::SQLite3)
add_test(NAME SaleRepositoryTest
         COMMAND SaleRepositoryTest ${CMAKE_SOURCE_DIR}/data/schema.sql)

# Enable compiler warnings for GCC and Clang
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(GrocerPOS PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()