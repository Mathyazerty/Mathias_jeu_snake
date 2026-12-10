cmake_minimum_required(VERSION 3.10)

project(IMAC_project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(FetchContent)

# Défini ou récupérer la librairie terminal_ctrl (commit fixé pour avoir la même version)
FetchContent_Declare(
    terminal_ctrl
    GIT_REPOSITORY https://github.com/dsmtE/terminal_ctrl
    GIT_TAG a911d289c86f812f02de5e16b4d39992b1d117cd
)

# Clone terminal_ctrl puis ajoute son CMakeLists.txt au projet
FetchContent_MakeAvailable(terminal_ctrl)

add_executable(helloImac src/helloImac.cpp)
add_executable(main src/main.cpp src/random.cpp)
target_compile_features(main PRIVATE cxx_std_20)

# terminal_ctrl
target_link_libraries(main PRIVATE terminal_ctrl)
