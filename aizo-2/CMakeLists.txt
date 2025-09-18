cmake_minimum_required(VERSION 3.15)
project(aizo_2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ścieżka do pliku konfiguracyjnego w folderze build
add_compile_definitions(
        CONFIG_PATH="${CMAKE_BINARY_DIR}/config.txt"  # Zmiana z SOURCE_DIR na BINARY_DIR
)

# Skopiuj config.txt do folderu build
configure_file(
        "${CMAKE_SOURCE_DIR}/config.txt"
        "${CMAKE_BINARY_DIR}/config.txt"
        COPYONLY
)

add_executable(${PROJECT_NAME}
        src/Config.cpp
        src/Algorithms.cpp
        src/Utils.cpp
        src/main.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
        "${CMAKE_SOURCE_DIR}/include"
)