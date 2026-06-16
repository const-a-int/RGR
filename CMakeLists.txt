cmake_minimum_required(VERSION 3.10)
project(Crypt VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Вспомогательные функции
add_library(temp STATIC src/temp.cpp)
target_include_directories(temp PUBLIC src)

# Библиотека Caesar
add_library(caesar SHARED libs/caesar/caesar.cpp)
target_include_directories(caesar PUBLIC libs/caesar)
target_compile_definitions(caesar PRIVATE CAESAR_EXPORTS)

# Библиотека Atbash
add_library(atbash SHARED libs/atbash/atbash.cpp)
target_include_directories(atbash PUBLIC libs/atbash)
target_compile_definitions(atbash PRIVATE ATBASH_EXPORTS)

# Библиотека Vernam
add_library(vernam SHARED libs/vernam/vernam.cpp)
target_include_directories(vernam PUBLIC libs/vernam)
target_compile_definitions(vernam PRIVATE VERNAM_EXPORTS)

# Основное приложение
add_executable(Crypt src/main.cpp)
target_include_directories(Crypt PRIVATE src)
target_link_libraries(Crypt PRIVATE temp caesar atbash vernam)